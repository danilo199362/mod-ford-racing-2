[CmdletBinding(DefaultParameterSetName='Release')]
param(
    [string]$Python,
    [Parameter(ParameterSetName='Release')][switch]$Verifica,
    [Parameter(ParameterSetName='Dev')][switch]$Sviluppo
)
$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
$Source = Join-Path $PSScriptRoot 'Sorgenti'
$Compiler = Join-Path $env:WINDIR 'Microsoft.NET\Framework64\v4.0.30319\csc.exe'
if (!(Test-Path -LiteralPath $Compiler -PathType Leaf)) { throw 'Serve .NET Framework 4.8 su Windows x64.' }

# A prepared Python can be used without pip or a network connection.
if (!$Python) {
    $Virtual = Join-Path $env:LOCALAPPDATA 'FR2-Build\DLL251-Python312'
    $Python = Join-Path $Virtual 'Scripts\python.exe'
    if (!(Test-Path -LiteralPath $Python -PathType Leaf)) {
        if (Get-Command py.exe -ErrorAction SilentlyContinue) {
            & py.exe -3.12 -m venv $Virtual
        } elseif (Get-Command python.exe -ErrorAction SilentlyContinue) {
            & python.exe -c "import sys; sys.exit(sys.version_info[:2] != (3,12))"
            if ($LASTEXITCODE) {throw 'Installa Python 3.12 x64 oppure usa -Python con un ambiente preparato.'}
            & python.exe -m venv $Virtual
        } else {throw 'Installa Python 3.12 x64 con il launcher py.exe.'}
        if ($LASTEXITCODE) {throw 'Creazione ambiente Python 3.12 non riuscita.'}
    }
    & $Python -I -m pip install --disable-pip-version-check --only-binary=:all: -r (Join-Path $Source 'requirements.txt')
    if ($LASTEXITCODE) {throw 'Installazione dipendenze non riuscita.'}
}
$Python = (Resolve-Path -LiteralPath $Python).Path
$Mode = if ($Sviluppo) {'dev'} else {'release'}
& $Python -B -E (Join-Path $Source 'ricompila.py') $Mode
if ($LASTEXITCODE) {throw 'Compilazione o verifica fallita. Eventuali risultati precedenti non sono validati da questa esecuzione.'}

