param([Parameter(Mandatory=$true)][string]$PayloadRoot,[string]$Compiler="ISCC.exe",[switch]$TestBuild,[string]$MusicPath)
$ErrorActionPreference="Stop"
$repo=Split-Path -Parent $PSScriptRoot
$payload=(Resolve-Path -LiteralPath $PayloadRoot).Path
if(!(Test-Path -LiteralPath (Join-Path $payload 'FL8 RENDER.exe')) -or !(Test-Path -LiteralPath (Join-Path $payload 'FL8 RENDER.vst3'))){throw 'Payload incompleto.'}
if($MusicPath){Copy-Item -LiteralPath (Resolve-Path -LiteralPath $MusicPath).Path -Destination (Join-Path $repo 'Installer/assets/music.ogg')}
python (Join-Path $PSScriptRoot 'prepare_music.py')
if($LASTEXITCODE -ne 0){throw 'No se pudo preparar la musica.'}
$payloadFiles=Join-Path $repo 'build/installer/payload-files.iss'
python (Join-Path $PSScriptRoot 'generate_payload.py') $payload $payloadFiles
if($LASTEXITCODE -ne 0){throw 'No se pudo generar la lista completa del payload.'}
$parameters=@(('/DPayloadDir='+$payload),('/DPayloadFiles='+$payloadFiles),('/DOutputDir='+(Join-Path $repo 'Dist')))
if($TestBuild){$parameters+='/DTestBuild=1'}
$parameters+=Join-Path $repo 'Installer/FL8Render.iss'
& $Compiler @parameters
if($LASTEXITCODE -ne 0){throw 'Fallo al compilar el instalador.'}
