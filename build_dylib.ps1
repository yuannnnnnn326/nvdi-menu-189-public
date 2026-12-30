#requires -Version 5.1
$ErrorActionPreference = 'Stop'
$Root = Split-Path -Parent $MyInvocation.MyCommand.Path
$Src = Join-Path $Root 'src'
$Out = Join-Path $Root '_link_output'
$Stubs = Join-Path $Root 'sdk_stubs'
$Log = Join-Path $Root 'BUILD_DYLIB.full.log'
New-Item -ItemType Directory -Force -Path $Out,$Stubs | Out-Null
$Zig = $env:ZIG_EXE
$SDK = $env:IOS_SDK
if (!$Zig -or !(Test-Path -LiteralPath $Zig)) { throw 'Set ZIG_EXE to Zig 0.13.0 executable' }
if (!$SDK -or !(Test-Path -LiteralPath $SDK)) { throw 'Set IOS_SDK to iPhoneOS16.5.sdk directory' }
if ((& $Zig version) -ne '0.13.0') { throw 'Expected Zig 0.13.0' }
$Python = Get-Command python.exe -ErrorAction SilentlyContinue
if (-not $Python) { $Python = Get-Command python -ErrorAction SilentlyContinue }
$Lines = New-Object System.Collections.Generic.List[string]
function Log([string]$s) { $Lines.Add($s); Write-Host $s }
function Run-Native([string]$Exe,[string[]]$NativeArgs) {
  Log ("COMMAND: {0} {1}" -f $Exe,($NativeArgs -join ' '))
  $o = @(& $Exe @NativeArgs 2>&1 | ForEach-Object { [string]$_ })
  $ec = $LASTEXITCODE
  foreach ($x in $o) { Log $x }
  Log ("EXIT_CODE: {0}" -f $ec)
  if ($ec -ne 0) { throw "Native command failed ($ec): $Exe" }
}
try {
  Log '===== BUILD154 MENU DYLIB LINK ====='
  Log ("TIME: {0}" -f (Get-Date -Format 'yyyy-MM-dd HH:mm:ss'))
  Log ("ROOT: {0}" -f $Root)
  if (-not $Zig) { throw 'ZIG_NOT_FOUND' }
  if (-not $SDK) { throw 'IOS_SDK_NOT_FOUND' }
  if (-not $Python) { throw 'PYTHON_NOT_FOUND' }
  $Dylib = Join-Path $Out 'Menu-OpenSource.dylib'
  if (Test-Path -LiteralPath $Dylib) { throw "REFUSE_OVERWRITE: $Dylib" }
  Log ("ZIG: {0}" -f $Zig)
  Log ("SDK: {0}" -f $SDK)
  Log ("PYTHON: {0}" -f $Python.Source)
  $SDKMap = @{
    'objc'=(Join-Path $SDK 'usr/lib/libobjc.A.tbd')
    'System'=(Join-Path $SDK 'usr/lib/libSystem.B.tbd')
    'UIKit'=(Join-Path $SDK 'System/Library/Frameworks/UIKit.framework/UIKit.tbd')
    'Foundation'=(Join-Path $SDK 'System/Library/Frameworks/Foundation.framework/Foundation.tbd')
    'CoreFoundation'=(Join-Path $SDK 'System/Library/Frameworks/CoreFoundation.framework/CoreFoundation.tbd')
    'CoreGraphics'=(Join-Path $SDK 'System/Library/Frameworks/CoreGraphics.framework/CoreGraphics.tbd')
    'ImageIO'=(Join-Path $SDK 'System/Library/Frameworks/ImageIO.framework/ImageIO.tbd')
  }
  foreach ($name in $SDKMap.Keys) {
    $from = $SDKMap[$name]
    if (-not (Test-Path -LiteralPath $from)) { throw "SDK_STUB_MISSING: $from" }
    Copy-Item -LiteralPath $from -Destination (Join-Path $Stubs ("lib{0}.tbd" -f $name)) -Force
    $a=(Get-FileHash -LiteralPath $from -Algorithm SHA256).Hash
    $b=(Get-FileHash -LiteralPath (Join-Path $Stubs ("lib{0}.tbd" -f $name)) -Algorithm SHA256).Hash
    if ($a -ne $b) { throw "SDK_STUB_COPY_MISMATCH: $name" }
    Log ("SDK_STUB_OK: {0} {1}" -f $name,$a)
  }
  $Inc = Join-Path $SDK 'usr/include'
  Run-Native $Zig @('clang','-target','arm64-apple-ios15.6','-I',$Inc,'-fobjc-arc','-fblocks','-Oz','-Wall','-Werror','-c',(Join-Path $Src 'zzr.m'),'-o',(Join-Path $Out 'zz.o'))
  $Objects = @((Join-Path $Out 'zz.o'))
  $LinkArgs = @('build-lib','-dynamic','-target','aarch64-ios.15.6','--sysroot',$SDK,('-L'+$Stubs),'-O','ReleaseSmall') + $Objects + @('-install_name','@rpath/Zouzhe.dylib','-lobjc','-lUIKit','-lFoundation','-lCoreFoundation','-lCoreGraphics','-lImageIO','-lSystem',('-femit-bin='+$Dylib))
  Run-Native $Zig $LinkArgs
  Run-Native $Python.Source @('-B',(Join-Path $Root 'audit_link_result.py'),$Root,$Dylib)
  Log 'RESULT: LINK_AND_SDK_RESOLUTION_PASS_REVIEW_REQUIRED'
} catch {
  Log ("ERROR: {0}" -f $_.Exception.Message)
  Log 'RESULT: FAIL'
  $global:LASTEXITCODE = 1
}
$Report = $Lines -join [Environment]::NewLine
try { Set-Content -LiteralPath $Log -Value $Report -Encoding UTF8 } catch {}

Write-Host ("LOG_FILE: {0}" -f $Log)
if ($Lines -contains 'RESULT: LINK_AND_SDK_RESOLUTION_PASS_REVIEW_REQUIRED') { return } else { throw 'BUILD_OR_SDK_IMPORT_AUDIT_FAILED; inspect BUILD_DYLIB.full.log' }
