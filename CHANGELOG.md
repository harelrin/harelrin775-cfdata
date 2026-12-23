# CF Data 版本日志

## beta1.2.1 · 2026-12-23

- 提交目录改为 `yyMMddHHmm-状态-题号`（北京时间），例如 `2612231909-AC-25B`；同名时加数字后缀。原提交 ID 仍保留在 `metadata.json`。
- 成功轮询时迁移旧目录，重判时随状态改名；抓取和本地代码库通过元数据中的 ID 关联记录，避免目录改名后读写错提交。

## beta1.2 · 2026-12-23

- 新增 `AC_PROBLEM_IDS.txt`：每次成功轮询后，从完整的公开提交历史整理 AC 题号，每题一行，自动去重并随归档同步。请求失败时保留上一份索引。
- 精简 `source.*` 的阅读入口：文件头一行记录题号、UTC 提交时间、判题状态、耗时和内存，方便 AI 直接读取。正文排版、`original.txt` 和 JSON 结构不变。
- 验证：用 164 条公开提交生成 76 道 AC 题的索引；逐字节核对 76 份旧源码的正文，并验证重判能更新索引和文件头。

### 运行内核与代码架构

沿用 beta1.1 的 WinForms + WebView2 界面和独立采集进程。本版只调整 API 轮询、源码归档和 Git 同步范围。

```text
collect.ps1 → user.status → 完整公开提交历史
    ├─ 筛选 OK、去重 → AC_PROBLEM_IDS.txt
    ├─ 最近 10 条 → recent.json；更新已有 metadata.json
    └─ 刷新已有 source.* 的头部 → Git 同步
source.ps1 → WebView2 抓取源码 → 按原规则排版 → 加头保存
```

| 代码入口 | 职责与调用关系 |
| --- | --- |
| `collect.ps1` | `Poll` 每轮通过一次压缩请求取得公开历史，更新 AC 索引和已归档的判题数据。只为最近 10 次提交新建归档，不批量补抓旧源码。`SyncData` 将 AC 索引与其他归档一起同步。 |
| `source.ps1` | 按原流程提取源码，C++ 仍先由 clang-format 排版，再加头保存。 |
| `submission-format.ps1` | 由采集和界面进程共用，统一生成和更新源码头部。 |

C++ 示例：`// CF: 709A 2026-12-17T09:08:16Z OK 187ms 0KiB`。

## beta1.1 · 2026-12-17

- 优化登录流程：启动时自动尝试 Codeforces Gmail 登录，识别登录成功后恢复源码抓取；保留手动登录和重试入口。
- 调整双页布局：左侧显示个人主页，右侧作为采集主界面。
- 验证：Gmail 登录后成功补抓提交 `402576245`。

### 运行内核与代码架构

CF Data 是用 **Windows PowerShell + .NET Windows Forms（WinForms）** 编写的桌面程序。界面、登录和源码采集由主进程负责，API 轮询和 Git 同步由另一个 PowerShell 进程负责。两者通过本地文件交换数据，不需要数据库或本地 Web 服务。

**浏览器内核**是基于 Chromium 的 Microsoft Edge WebView2。左侧 `$profile` 显示个人主页，右侧 `$web` 负责登录和访问提交详情。两个控件共用 `.git/webprofile`，可以共享站点登录状态，但不等于复用外部 Edge 的登录，也不保证会话永不过期。本地代码库使用原生 WinForms 控件，不通过浏览器渲染。

```text
start.cmd（可选） → CF Data.vbs → powershell.exe -STA → source.ps1
    ├─ 左侧 WebView2：个人主页
    ├─ 右侧 WebView2：登录 → 提交详情 → 提取源码 → C++ 排版
    ├─ 同进程加载 archive.ps1：读取本地归档 → 提交列表与代码预览
    └─ 启动后台 powershell.exe → collect.ps1
        ├─ curl → user.status → recent.json 与各提交的 metadata.json
        └─ Git → 提交归档变化 → 独立 git push 进程 → origin/main
```

| 代码入口 | 职责与调用关系 |
| --- | --- |
| `CF Data.vbs`、`start.cmd` | 启动器将工作目录设为仓库根目录，隐藏控制台并以 STA 模式启动主窗口。 |
| `source.ps1` | `Application.Run` 驱动窗口消息循环。`StartLogin`、`UpdateLogin`、`FinishLogin` 管理登录；`ScanStep` 通过 `ExecuteScriptAsync` 读取页面 DOM，检查提交路径并保存源码。扫描计时器间隔 250 毫秒，状态与日志刷新间隔 1.2 秒；两者都不是 API 请求频率。 |
| `collect.ps1` | `Poll` 每 10 秒查询最近 10 条提交，`Save` 仅在内容变化时更新 JSON。`SyncData` 检查归档差异、提交并按开关或手动请求推送。推送在独立进程中执行，网络等待不阻塞下一轮 API 轮询。 |
| `archive.ps1` | 主脚本直接加载其函数。`OpenArchive` 创建窗口，`FillArchive` 枚举已有源码并关联元数据，`ReadSelection` 在原始版与格式化版之间切换。 |

**一条提交如何进入仓库：** 后台先写 `submissions/<id>/metadata.json`，主窗口据此查找缺失源码并访问详情页。C++ 的网页提取版保存为 `original.txt`，另用 `clang-format` 按 `.clang-format` 生成 Allman 风格的 `source.cpp`。后台下一次检查到文件变化时再提交。因此，同一条 CF 提交的元数据和源码可能分两次进入 Git；等待登录期间，公开 API 仍可独立更新。

**进程协调：** `.git/` 下的 `view.lock` 和 `poll.lock` 分别防止主窗口和后台重复运行。`paused`、`stop` 传递暂停与停止信号，`enable-push` 保存自动推送开关，`push-now` 是一次性推送请求。这些本机状态不随 Git 同步。

## beta1.0 · 2026-12-17

首个 Windows 桌面版。为 harelrin775 归档 Codeforces 提交，保留 AC 和失败记录，便于按提交编号对照修改过程。版本基线见 Git 标签 `beta1.0`，之后的自动归档继续写入 `main`。

### 采集与文件

- `collect.ps1` 通过 curl 调用公开的 `user.status`，正常时每 10 秒查询最近 10 条，失败后约 30 秒重试。无需 CF API Key。`recent.json` 保存最近列表，`submissions/<id>/metadata.json` 保存单次提交的 API 记录，包括题目、时间、语言、判题结果、通过点数、耗时和内存等。
- 官方接口不提供源码，直接请求详情页曾返回 403。`source.ps1` 使用 Edge WebView2 访问可见的 contest 或 problemset 提交页，核对域名和路径再提取 `pre#program-source-text`。缺失源码会重试，普通页面等待约 25 秒，重试间隔约 15 分钟，可点“继续抓取”重排队列。
- 修复高亮页面直接读取 textContent 丢失换行、导致 `//` 注释吞掉后续代码的问题。按列表行提取，必要时使用 innerText。C++ 保存网页提取版 `original.txt`，再按 `.clang-format` 用 clang-format 生成 Allman 风格 `source.cpp`。Python 保存 `source.py`，其余语言保存 `source.txt`。网页提取版不保证与原始上传文件逐字节一致。

### 窗口和操作

- 双击 `CF Data.vbs` 隐藏 PowerShell 控制台；`start.cmd` 也会调用该入口。最小化继续运行，关闭主窗口或运行 `stop.cmd` 停止。未配置开机自启。
- WinForms 标准消息循环和定时器替代阻塞等待。按钮具有悬浮、按下反馈，工具栏独立布局。支持暂停与恢复、手动推送、自动推送、登录、继续抓取、外部 Edge 查看和打开仓库。验证过暂停/恢复、移动、缩放、关闭和重启。
- 默认最大化，左侧为抓取页，右侧独立显示个人主页，自适应缩放以容纳个人信息、Rating 曲线和提交日历。日志区可拖动、收起和复制，使用深色背景及 Cascadia Code 12pt。
- `archive.ps1` 用原生 ListView 和 RichTextBox 展示本地提交编号、时间、用户、题目、语言、判题、耗时及内存。支持刷新、选择记录、切换原始与格式化源码。读取本地文件不依赖网页。

### 同步与维护

- 数据变化时仅对 `recent.json` 和 `submissions/` 自动提交。推送目标为 `origin/main`；推送会包含 main 上所有尚未上传的提交。`.git/enable-push` 表示自动推送开启，`.git/push-now` 请求手动推送。程序代码和文档需要单独提交。
- 修复状态栏残留旧错误，提交前检查暂存差异，记录 Git 返回信息。曾遇到 GitHub 443 超时，改为独立进程推送，识别系统的本地 HTTP 代理，失败后等待约 40 秒重试。已通过远端提交号验证自动推送，早期一次 `git commit failed` 的具体原因未能追溯。
- 环境：Windows PowerShell STA、WinForms、curl、Edge WebView2 Runtime、GitHub Desktop 内置 Git 或 Git、Visual Studio x64 LLVM 或独立 clang-format。首次运行从 NuGet 获取 WebView2 SDK。PowerShell 中文脚本使用 UTF-8 BOM。
- 排障顺序：`.git/last-poll.txt` 检查 API；`.git/source.log` 查看页面、登录与提取；`.git/collector.log`、`.git/git.log`、`.git/sync.txt` 检查提交和推送。`.git/view.lock`、`.git/poll.lock` 控制单实例；重启前等旧进程退出。浏览器数据位于 `.git/webprofile`，不进仓库，不上传登录资料。

### 验证与边界

- 发布前已提交的归档快照：10 份元数据、9 份源码。已实测本地代码库读取、Allman 样例、主页加载、字体加载和无人点击 GitHub Desktop 的自动推送。源码覆盖率与 API 记录数分开统计。
- 仅轮询最新 10 条，离线跨度超过 10 次提交时可能漏记，较早重判没有全面回查。未实现全部历史回填、逐测试点详情、统计索引或全天候守护。
- 两个内置页面共用固定配置，外部 Edge 独立。登录页尝试勾选“记住我”，遇到登录或网站验证时停留等待。此前成功登录由用户手动完成，重启曾检测到 `signedIn=false`；跨重启保持登录仍待验证。网站验证可能仍需人工处理。主页三块内容能否同时完整显示取决于分辨率与网页布局。

### 工程里程碑

| 提交 | 内容 |
| --- | --- |
| `b694471` | API 归档、WebView2 源码采集和启动脚本 |
| `c0f2fa5`、`c0321d1` | 控制面板、推送开关、进程重启协调 |
| `167248d` | 窗口响应、按钮反馈及工具栏分区 |
| `a20ae01` | 日志、源码换行修复与 Allman 排版 |
| `fd121e9`、`e303dad` | 异步推送、超时日志、备用提交页及计数修正 |
| `3638dfa` | 双页面、登录提示、隐藏启动及原生代码库 |
