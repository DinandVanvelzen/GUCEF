@echo off
setlocal
for /f "delims=" %%i in ('git rev-parse --show-toplevel') do set REPO_ROOT=%%i
git -C "%REPO_ROOT%" config core.hooksPath scripts/git-hooks
echo GUCEF git hooks installed (core.hooksPath = scripts/git-hooks).
endlocal
