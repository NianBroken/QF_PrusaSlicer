param([Parameter(Mandatory)][version] $MinimumVersion)

$ErrorActionPreference = 'Stop'
$runtime = Join-Path ([Environment]::SystemDirectory) 'vcruntime140.dll'
$downloadUrl = 'https://aka.ms/vs/17/release/vc_redist.x64.exe'

function Test-RuntimeVersion {
    (Test-Path -LiteralPath $runtime -PathType Leaf) -and
        (Get-Item -LiteralPath $runtime).VersionInfo.FileVersionRaw -ge $MinimumVersion
}

if (Test-RuntimeVersion) { exit 0 }

$download = Join-Path $PSScriptRoot 'vc_redist.x64.exe'
try {
    Invoke-WebRequest -UseBasicParsing -Uri $downloadUrl -OutFile $download -TimeoutSec 120
    $signature = Get-AuthenticodeSignature -LiteralPath $download
    if ($signature.Status -ne 'Valid' -or $signature.SignerCertificate.Subject -notmatch '(^|, )CN=Microsoft Corporation(,|$)') {
        throw 'Visual C++ runtime signature verification failed.'
    }

    $installer = Start-Process -FilePath $download -ArgumentList '/install', '/quiet', '/norestart' -WindowStyle Hidden -Wait -PassThru
    try {
        if ($installer.ExitCode -notin 0, 3010) {
            throw "Visual C++ runtime installation returned $($installer.ExitCode)."
        }
        if (-not (Test-RuntimeVersion)) {
            throw 'The requested Visual C++ runtime version is not available.'
        }
    } finally {
        $installer.Dispose()
    }
} finally {
    if (Test-Path -LiteralPath $download) { Remove-Item -LiteralPath $download -Force }
}
