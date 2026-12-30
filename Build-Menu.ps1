#requires -Version 5.1
param(
 [Parameter(Mandatory=$true)][string]$SourceIPA,
 [Parameter(Mandatory=$true)][string]$Zig,
 [Parameter(Mandatory=$true)][string]$SDK,
 [Parameter(Mandatory=$true)][string]$OutputIPA,
 [string]$NativePatch = $env:NVDI_NATIVE_PATCH_FILE,
 [ValidateRange(154,2147483647)][int]$Build=154
)
$ErrorActionPreference = 'Stop'
$SourceIPA = (Resolve-Path -LiteralPath $SourceIPA).Path
$env:ZIG_EXE = (Resolve-Path -LiteralPath $Zig).Path
$env:IOS_SDK = (Resolve-Path -LiteralPath $SDK).Path
$OutputIPA = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($OutputIPA)
New-Item -ItemType Directory -Force -Path (Split-Path -Parent $OutputIPA) | Out-Null
if (![string]::IsNullOrWhiteSpace($NativePatch)) {
  $NativePatch = (Resolve-Path -LiteralPath $NativePatch).Path
  if ((Get-FileHash -LiteralPath $NativePatch -Algorithm SHA256).Hash.ToLower() -ne '5e62cc2ab0053936e0ed88d13a8854d1e363eb5233a46994d733d2c76d0bdf1c') { throw 'Unexpected legacy reference' }
  Write-Host 'Legacy reference verified. Building from assembly sources.'
}
if ((Test-Path -LiteralPath $OutputIPA) -or (Test-Path -LiteralPath ($OutputIPA+'.partial'))) { throw 'Choose a new IPA output path' }
if ((Get-FileHash -LiteralPath $SourceIPA -Algorithm SHA256).Hash -ne 'b9b3e173420819de8b3081d6ca8226b0334b51d35841cdf89d32b98fc7aa4aa2') { throw 'Wrong source IPA. Expected original 1.89.' }
python -B -c 'import yaml'
if ($LASTEXITCODE -ne 0) { throw 'Install requirements.txt with Python first' }
$Work = Join-Path $PSScriptRoot ('runs\'+[Guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $Work | Out-Null
Write-Host "Build evidence: $Work"
foreach ($name in @('src','native','assemble_native.py','prepare_constants.py','verification_ranges.json','build_dylib.ps1','sdk_import_audit.py','audit_link_result.py','imports148.json','menu_policy.py','integrate.py','normalize.py','align_linkedit.py','tests')) {
  Copy-Item -LiteralPath (Join-Path $PSScriptRoot $name) -Destination $Work -Recurse
}
$RunPatch = Join-Path $Work 'native189.txt'
python -B (Join-Path $Work 'assemble_native.py')
if ($LASTEXITCODE -ne 0) { throw 'Native source build failed' }
python -B (Join-Path $Work 'tests/check_native.py')
if ($LASTEXITCODE -ne 0) { throw 'Native verification failed' }
python -B (Join-Path $Work 'prepare_constants.py') $SourceIPA
if ($LASTEXITCODE -ne 0) { throw 'Verification constants failed' }
& (Join-Path $Work 'build_dylib.ps1')
if ($LASTEXITCODE -ne 0) { throw 'Build or import audit failed' }
python -B (Join-Path $Work 'integrate.py') $SourceIPA $OutputIPA --build $Build --native-patch $RunPatch | Tee-Object -FilePath (Join-Path $Work 'result.json')
if ($LASTEXITCODE -ne 0) { throw 'Integration failed' }
python -B (Join-Path $Work 'tests\check_menu.py') $OutputIPA (Join-Path $Work 'DYLIB_LINK_DIFF.json') | Tee-Object -FilePath (Join-Path $Work 'FINAL_IPA_CHECK.full.log')
if ($LASTEXITCODE -ne 0) { throw 'Final IPA structural check failed' }
Write-Host "Unsigned IPA: $OutputIPA"
