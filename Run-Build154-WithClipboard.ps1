#requires -Version 5.1
param(
    [string]$SourceIPA = $env:NVDI_SOURCE_IPA,
    [string]$Zig = $env:NVDI_ZIG_EXE,
    [string]$SDK = $env:NVDI_IOS_SDK,
    [string]$NativePatch = $env:NVDI_NATIVE_PATCH_FILE,
    [string]$OutputIPA = $(if ($env:NVDI_OUTPUT_IPA) { $env:NVDI_OUTPUT_IPA } else { Join-Path $PSScriptRoot 'output\menu-154-unsigned.ipa' })
)
$ErrorActionPreference = 'Continue'
$Root = $PSScriptRoot
$SourceIPA = (Resolve-Path -LiteralPath $SourceIPA).Path
$Zig = (Resolve-Path -LiteralPath $Zig).Path
$SDK = (Resolve-Path -LiteralPath $SDK).Path
$OutputIPA = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($OutputIPA)
$OutputDir = Split-Path -Parent $OutputIPA
$Log = Join-Path $Root 'RUN_BUILD154.full.log'
$Captured = New-Object System.Collections.Generic.List[string]
$ExitCode = 1
try {
    if ([string]::IsNullOrWhiteSpace($SourceIPA)) { throw 'Set NVDI_SOURCE_IPA or pass -SourceIPA to the original supported 1.89 IPA.' }
    if ([string]::IsNullOrWhiteSpace($Zig)) { throw 'Set NVDI_ZIG_EXE or pass -Zig to Zig 0.13.0.' }
    if ([string]::IsNullOrWhiteSpace($SDK)) { throw 'Set NVDI_IOS_SDK or pass -SDK to iPhoneOS16.5.sdk.' }
    New-Item -ItemType Directory -Force -Path $OutputDir | Out-Null
    if (!(Test-Path -LiteralPath $SourceIPA)) { throw "SOURCE_IPA_NOT_FOUND: $SourceIPA" }
    if (!(Test-Path -LiteralPath $Zig)) { throw "ZIG_NOT_FOUND: $Zig" }
    if (!(Test-Path -LiteralPath $SDK)) { throw "SDK_NOT_FOUND: $SDK" }
    if (Test-Path -LiteralPath $OutputIPA) { throw "OUTPUT_ALREADY_EXISTS; choose a fresh name: $OutputIPA" }
    Set-Location -LiteralPath $Root
    $Captured.Add('===== 女帝 build154 Windows 正式构建 =====')
    $Captured.Add("TIME: $(Get-Date -Format 'yyyy-MM-dd HH:mm:ss')")
    $Captured.Add("SOURCE_IPA: $SourceIPA")
    $Captured.Add("ZIG: $Zig")
    $Captured.Add("SDK: $SDK")
    $Captured.Add("OUTPUT_IPA: $OutputIPA")
    $Captured.Add('===== Install Python requirements =====')
    python -m pip install -r (Join-Path $Root 'requirements.txt') *>&1 | ForEach-Object { $line = [string]$_; $Captured.Add($line); Write-Host $line }
    $pipExit = $LASTEXITCODE
    if ($pipExit -ne 0) { throw "PIP_INSTALL_FAILED: exit $pipExit" }
    $Captured.Add('===== Build, link, SDK audit, integrate and verify IPA =====')
    & (Join-Path $Root 'Build-Menu.ps1') -SourceIPA $SourceIPA -Zig $Zig -SDK $SDK -OutputIPA $OutputIPA -NativePatch $NativePatch -Build 154 *>&1 | ForEach-Object {
        $line = [string]$_
        $Captured.Add($line)
        Write-Host $line
    }
    $ExitCode = $LASTEXITCODE
    if ($null -eq $ExitCode) { $ExitCode = 0 }
} catch {
    $Captured.Add(('ERROR: ' + ($_ | Out-String).Trim()))
    Write-Host ('ERROR: ' + ($_ | Out-String).Trim())
    $ExitCode = 1
}
$Captured.Add("EXIT_CODE: $ExitCode")
$Captured.Add("LOG_FILE: $Log")
$Full = $Captured -join [Environment]::NewLine
Set-Content -LiteralPath $Log -Value $Full -Encoding UTF8
Set-Clipboard -Value $Full
Write-Host ''
Write-Host '===== COMPLETE OUTPUT COPIED TO CLIPBOARD ====='
Write-Host "LOG_FILE: $Log"
Write-Host "EXIT_CODE: $ExitCode"
if ($ExitCode -ne 0) { throw "BUILD154_FAILED: exit $ExitCode; full output is in clipboard and RUN_BUILD154.full.log" }
return
