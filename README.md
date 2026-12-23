# CF Data

双击 `CF Data.vbs` 启动。可在窗口暂停/恢复、手动推送或切换自动推送；关闭窗口会停止采集。源码需要登录时，请用窗口内的 Edge，外部 Edge 的会话不共享。

## 归档入口

- `AC_PROBLEM_IDS.txt`：账号在 Codeforces 公开 API 中至少有一次 `OK` 提交的题号，每题一行，如 `25B`。每轮成功抓取后重建，内容不变则不写文件。自定义题集用 `题集/题号` 区分。
- `recent.json`：最近 10 次提交。`submissions/<提交编号>/metadata.json` 保留该次提交的详细判题数据；AC 题号表可能包含尚未归档源码的旧题。
- `submissions/<提交编号>/source.*`：头部一行是题号、UTC 提交时间、API 判题、耗时和内存，空格分隔；缺失值为 `?`，内存不能整除 1024 时保留原始 `B`。C++ 示例：

  ```cpp
  // CF: 25B 2026-12-23T11:09:19Z OK 46ms 128KiB
  ```

  Python 用 `#` 注释，shebang 或编码声明留在原位置；`source.txt` 是纯文本归档。已有源码正文不重新排版，`original.txt` 不加头。
