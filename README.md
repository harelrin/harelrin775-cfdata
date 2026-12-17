# harelrin775 Codeforces archive

Windows: run start.cmd from the repository, leave the collector browser open, and complete Codeforces login or verification there if requested. Run stop.cmd to stop both workers (a pending page may take 90 seconds). Requires GitHub Desktop or Git and Edge WebView2. First run downloads the WebView2 SDK from NuGet.

recent.json contains the last ten API records, polled every ten seconds when healthy. submissions/<id>/metadata.json keeps observed records; source.cpp, source.py or source.txt is saved separately once visible on the submission page. Missing sources retry after 15 minutes. Gaps longer than ten submissions are not backfilled. Local browser profile and logs live under .git and are not shared.

Publish as a private GitHub repository with origin/main. After verifying the private destination and a successful manual Git push, opt in to automatic pushes by creating the empty local file .git/enable-push. Without that flag, changes are only committed locally.
