param(
    [Parameter(Mandatory)][string] $BuildDirectory,
    [Parameter(Mandatory)][string] $DependencyDirectory,
    [Parameter(Mandatory)][string] $OutputDirectory,
    [string] $Nsis
)

$ErrorActionPreference = 'Stop'
[Console]::InputEncoding = [Text.UTF8Encoding]::new($false)
[Console]::OutputEncoding = [Text.UTF8Encoding]::new($false)
$OutputEncoding = [Console]::OutputEncoding

$workspace = (Get-Item (Join-Path $PSScriptRoot '..')).FullName
$build = (Get-Item -LiteralPath $BuildDirectory).FullName
$dependencies = (Get-Item -LiteralPath $DependencyDirectory).FullName
$output = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($OutputDirectory)
$x86Programs = [Environment]::GetFolderPath('ProgramFilesX86')
$release = Join-Path $build 'src/Release'

function Invoke-PackageTool {
    param([string] $Program, [string[]] $Arguments, [string] $Log)
    & $Program @Arguments 2>&1 | ForEach-Object { $_.ToString() } | Set-Content -LiteralPath $Log -Encoding UTF8
    if ($LASTEXITCODE -ne 0) { throw "$Program 执行失败，详见 $Log" }
}

function Get-VersionSetting {
    param([string] $Name)
    $nameMatch = [regex]::Match($versionFile, ('(?m)^set\(' + $Name + '\s+"([^"]+)"\)'))
    if (-not $nameMatch.Success) { throw "工程版本定义缺少 $Name" }
    $nameMatch.Groups[1].Value
}

function Escape-NsisPath {
    param([string] $Path)
    # NSIS 将美元符号用于脚本变量，因此路径中的字面美元符号需要转义。
    $Path.Replace('$', '$$')
}

$versionFile = Get-Content -LiteralPath (Join-Path $workspace 'version.inc') -Raw -Encoding UTF8
$app = Get-VersionSetting 'SLIC3R_APP_NAME'
$appKey = Get-VersionSetting 'SLIC3R_APP_KEY'
$englishName = Get-VersionSetting 'SLIC3R_APP_ENGLISH_NAME'
$chineseName = Get-VersionSetting 'SLIC3R_APP_CHINESE_NAME'
$publisher = Get-VersionSetting 'SLIC3R_PUBLISHER_NAME'
$ownership = (Get-VersionSetting 'SLIC3R_OWNERSHIP_NOTICE').Replace('${SLIC3R_APP_NAME}', $app).Replace('${SLIC3R_PUBLISHER_NAME}', $publisher)
$ownershipDocument = (Get-Content -LiteralPath (Join-Path $workspace 'LICENSE') -Raw -Encoding UTF8).Trim()
$ownershipWeb = Get-Content -LiteralPath (Join-Path $build 'project_ownership.js') -Raw -Encoding UTF8
if ($ownershipDocument -ne $ownership -or -not $ownershipWeb.Contains($ownership)) {
    throw '项目归属文案与版本配置不一致'
}
$viewer = Get-VersionSetting 'SLIC3R_VIEWER_NAME'
$editorExe = (Get-VersionSetting 'SLIC3R_WIN_EDITOR') + '.exe'
$consoleExe = (Get-VersionSetting 'SLIC3R_WIN_CONSOLE') + '.exe'
$viewerExe = (Get-VersionSetting 'SLIC3R_WIN_VIEWER') + '.exe'
$engine = "$appKey.dll"
$runtimeFiles = @($engine, $editorExe, $consoleExe, $viewerExe,
    'libgmp-10.dll', 'libmpfr-4.dll', 'OCCTWrapper.dll')
$version = Get-VersionSetting 'SLIC3R_VERSION'
$fileVersion = Get-VersionSetting 'SLIC3R_RC_VERSION_DOTS'
$commit = & git -C $workspace rev-parse HEAD
if ($LASTEXITCODE -ne 0 -or $commit -notmatch '^[a-f0-9]{40}$') { throw '无法读取当前源码提交' }
$cache = Get-Content -LiteralPath (Join-Path $build 'CMakeCache.txt') -Encoding UTF8
$sourceEntry = $cache | Where-Object { $_ -like 'CMAKE_HOME_DIRECTORY:INTERNAL=*' } | Select-Object -First 1
if (-not $sourceEntry) { throw '构建缓存缺少源码目录' }
$buildSource = Get-Item -LiteralPath ($sourceEntry -split '=', 2)[1]
$resolvedBuildSource = if ($buildSource.LinkType) { $buildSource.ResolveLinkTarget($true).FullName } else { $buildSource.FullName }
if ([IO.Path]::GetFullPath($resolvedBuildSource) -ne $workspace) { throw '构建缓存指向其他源码目录' }
$prefixEntry = $cache | Where-Object { $_ -match '^CMAKE_PREFIX_PATH:[^=]+=' } | Select-Object -First 1
if (-not $prefixEntry) { throw '构建缓存缺少依赖安装目录' }
$dependencyPrefixes = ($prefixEntry -split '=', 2)[1] -split ';' | Where-Object { $_ }
$dependencyIsUsed = $dependencyPrefixes | Where-Object {
    $relative = [IO.Path]::GetRelativePath($dependencies, [IO.Path]::GetFullPath($_))
    -not [IO.Path]::IsPathRooted($relative) -and $relative -notmatch '^\.\.(?:[\\/]|$)'
}
if (-not $dependencyIsUsed) { throw '构建缓存指向其他依赖目录' }
$moduleHash = (Get-FileHash -LiteralPath (Join-Path $release $engine)).Hash
$buildId = $commit.Substring(0, 12) + '-' + $moduleHash.Substring(0, 8).ToLowerInvariant()
$packageName = "$app-$version-$buildId-x64-setup.exe"

if (-not $Nsis) {
    $command = Get-Command makensis.exe -ErrorAction SilentlyContinue
    $Nsis = if ($command) { $command.Source } else { Join-Path $x86Programs 'NSIS/makensis.exe' }
}
$Nsis = (Get-Item -LiteralPath $Nsis).FullName
$sevenZip = (Get-Command 7z.exe).Source
$cmake = (Get-Command cmake.exe).Source
$python = (Get-Command python.exe).Source
$vswhere = Join-Path $x86Programs 'Microsoft Visual Studio/Installer/vswhere.exe'
$vs = & $vswhere -latest -products '*' -version '[17.0,18.0)' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if ($LASTEXITCODE -ne 0 -or -not $vs) { throw '没有找到 Visual Studio 2022 x64 工具链' }
$msvcVersion = (Get-Content -LiteralPath (Join-Path $vs 'VC/Auxiliary/Build/Microsoft.VCToolsVersion.default.txt') -Raw -Encoding UTF8).Trim()
$dumpbin = Join-Path $vs "VC/Tools/MSVC/$msvcVersion/bin/Hostx64/x64/dumpbin.exe"
$crt = Get-ChildItem -LiteralPath (Join-Path $vs 'VC/Redist/MSVC') -Directory |
    Where-Object { $_.Name -match '^\d+\.\d+\.\d+$' } |
    Sort-Object { [version]$_.Name } -Descending |
    ForEach-Object { Join-Path $_.FullName 'x64/Microsoft.VC143.CRT' } |
    Where-Object { Test-Path -LiteralPath (Join-Path $_ 'vcruntime140.dll') -PathType Leaf } |
    Select-Object -First 1
if (-not $crt) { throw '没有找到 MSVC x64 可再分发运行库' }
$crtVersion = (Get-Item -LiteralPath (Join-Path $crt 'vcruntime140.dll')).VersionInfo.FileVersionRaw.ToString()
$crtNames = @(Get-ChildItem -LiteralPath $crt -File -Filter '*.dll' | ForEach-Object Name)
$ensureRuntime = Join-Path $PSScriptRoot 'ensure_windows_runtime.ps1'

foreach ($file in $runtimeFiles) {
    if (-not (Test-Path -LiteralPath (Join-Path $release $file) -PathType Leaf)) { throw "Release 输出缺少 $file" }
}
$work = Join-Path $output (Get-Date -Format 'yyyyMMdd-HHmmss-fff')
$stage = Join-Path $work 'stage'
$art = Join-Path $work 'art'
$setup = Join-Path $work $packageName
$installList = Join-Path $work 'install-files.nsh'
$removeList = Join-Path $work 'remove-files.nsh'
$removeDirs = Join-Path $work 'remove-directories.nsh'
$template = Join-Path $workspace 'src/platform/msw/BrandInstaller.nsi'
$generator = Join-Path $PSScriptRoot 'generate_brand_assets.py'
[IO.Directory]::CreateDirectory($work) | Out-Null
$sourceFiles = @(& git -C $workspace -c core.quotepath=false ls-files --cached --others --exclude-standard)
if ($LASTEXITCODE -ne 0) { throw '无法读取源码文件列表' }
$sourceManifestPath = Join-Path $work 'source-manifest.json'
$sourceManifest = foreach ($relative in $sourceFiles | Sort-Object -Unique) {
    $file = Join-Path $workspace $relative
    if (Test-Path -LiteralPath $file -PathType Leaf) {
        [pscustomobject]@{ Path = $relative; SHA256 = (Get-FileHash -LiteralPath $file).Hash }
    }
}
$sourceManifest | ConvertTo-Json -Depth 3 | Set-Content -LiteralPath $sourceManifestPath -Encoding UTF8
$sourceHash = (Get-FileHash -LiteralPath $sourceManifestPath).Hash
Invoke-PackageTool $python @('-X', 'utf8', $generator, '--check') (Join-Path $work 'brand-assets.log')
Invoke-PackageTool $python @('-X', 'utf8', $generator, '--installer-art', $art) (Join-Path $work 'installer-art.log')
Invoke-PackageTool $cmake @('--install', $build, '--config', 'Release', '--prefix', $stage) (Join-Path $work 'stage.log')

foreach ($file in $runtimeFiles) {
    $source = Join-Path $release $file
    $target = Join-Path $stage $file
    if (-not (Test-Path -LiteralPath $target -PathType Leaf)) { Copy-Item -LiteralPath $source -Destination $target }
    if ((Get-FileHash -LiteralPath $source).Hash -ne (Get-FileHash -LiteralPath $target).Hash) {
        throw "暂存文件与 Release 构建产物不符 $file"
    }
}
foreach ($file in $editorExe, $consoleExe, $viewerExe, 'libgmp-10.dll', 'libmpfr-4.dll') {
    $versionInfo = (Get-Item -LiteralPath (Join-Path $stage $file)).VersionInfo
    if ($versionInfo.CompanyName -ne $publisher -or $versionInfo.LegalCopyright -ne $ownership) {
        throw "暂存文件的归属信息与版本配置不一致 $file"
    }
}
Copy-Item -LiteralPath (Join-Path $workspace 'LICENSE') -Destination (Join-Path $stage '项目归属.txt')

$system = [Environment]::SystemDirectory
$imports = foreach ($binary in Get-ChildItem -LiteralPath $stage -File -Recurse | Where-Object Extension -In '.exe', '.dll') {
    $headers = @(& $dumpbin /HEADERS /DEPENDENTS $binary.FullName)
    if ($LASTEXITCODE -ne 0 -or -not ($headers -match '8664 machine \(x64\)')) { throw "无法验证 x64 二进制 $($binary.Name)" }
    foreach ($line in $headers | Where-Object { $_ -match '^\s+[\w.-]+\.dll\s*$' } | Sort-Object -Unique) {
        $import = $line.Trim()
        $location = if ((Test-Path -LiteralPath (Join-Path $binary.DirectoryName $import) -PathType Leaf) -or
            (Test-Path -LiteralPath (Join-Path $stage $import) -PathType Leaf)) {
            '安装包'
        } elseif ($import -in $crtNames) {
            'Windows Visual C++ 运行库'
        } elseif ($import -match '^(api|ext)-ms-win-' -or (Test-Path -LiteralPath (Join-Path $system $import) -PathType Leaf)) {
            'Windows'
        } else {
            throw "运行库缺失 $($binary.Name) 引用 $import"
        }
        "$($binary.Name) -> $import -> $location"
    }
}
$imports | Set-Content -LiteralPath (Join-Path $work 'runtime-imports.txt') -Encoding UTF8

@("$app $version", $englishName, $chineseName, $ownership, "Build date: $((Get-Date).ToString('yyyy-MM-dd'))",
    "Source commit: $commit", "Source manifest SHA-256: $sourceHash", "MSVC: $msvcVersion") |
    Set-Content -LiteralPath (Join-Path $stage 'Local build provenance.txt') -Encoding UTF8
$entries = @(Get-ChildItem -LiteralPath $stage -Recurse -Force)
if ($entries | Where-Object { $_.Attributes -band [IO.FileAttributes]::ReparsePoint }) { throw '暂存目录含有重解析点' }
$foreignRuntime = $entries | Where-Object { $_.Name -in $crtNames -or $_.Name -eq 'WebView2Loader.dll' }
if ($foreignRuntime) { throw '暂存目录含有独立部署的系统运行库' }
$files = @($entries | Where-Object { -not $_.PSIsContainer } | Sort-Object FullName)
if (-not ($files.Name -contains 'OLEYA.svg' -and $files.Name -contains 'OLEYA.png')) { throw '暂存目录缺少原始 OLEYA 素材' }

$manifest = foreach ($file in $files) {
    [pscustomobject]@{
        RelativePath = [IO.Path]::GetRelativePath($stage, $file.FullName)
        Bytes = $file.Length
        SHA256 = (Get-FileHash -LiteralPath $file.FullName).Hash
    }
}
$manifest | ConvertTo-Json -Depth 3 | Set-Content -LiteralPath (Join-Path $work 'payload-manifest.json') -Encoding UTF8

# 安装和卸载共用暂存清单，卸载逐项移除安装包拥有的文件。
$installLines = foreach ($group in $files | Group-Object DirectoryName) {
    $relative = Escape-NsisPath ([IO.Path]::GetRelativePath($stage, $group.Name))
    $destination = if ($relative -eq '.') { '$INSTDIR' } else { '$INSTDIR\' + $relative }
    'SetOutPath "{0}"' -f $destination
    'IfErrors install_failed'
    foreach ($file in $group.Group) {
        'File "{0}"' -f (Escape-NsisPath $file.FullName)
        'IfErrors install_failed'
    }
}
$removeLines = foreach ($item in $manifest) {
    $relative = Escape-NsisPath $item.RelativePath
    'IfFileExists "$INSTDIR\{0}" 0 +2' -f $relative
    'Delete "$INSTDIR\{0}"' -f $relative
}
$directoryLines = foreach ($dir in $entries | Where-Object PSIsContainer | Sort-Object { $_.FullName.Length } -Descending) {
    $relative = Escape-NsisPath ([IO.Path]::GetRelativePath($stage, $dir.FullName))
    'RMDir "$INSTDIR\{0}"' -f $relative
}
$installLines | Set-Content -LiteralPath $installList -Encoding utf8BOM
$removeLines | Set-Content -LiteralPath $removeList -Encoding utf8BOM
$directoryLines | Set-Content -LiteralPath $removeDirs -Encoding utf8BOM
$defines = @{
    APP_KEY = $appKey; APP_LABEL = $app; VIEWER_LABEL = $viewer; EDITOR_EXE = $editorExe; VIEWER_EXE = $viewerExe
    APP_VERSION = $version; FILE_VERSION = $fileVersion; BUILD_ID = $buildId; APP_ENGLISH_NAME = $englishName
    PUBLISHER = $publisher; OWNERSHIP = $ownership; VC_RUNTIME_VERSION = $crtVersion; RUNTIME_SETUP = $ensureRuntime
    SETUP = $setup; STAGE = $stage; ART = $art; INSTALL_LIST = $installList; REMOVE_LIST = $removeList; REMOVE_DIRS = $removeDirs
}
$nsisArgs = @('/V3', '/WX', '/INPUTCHARSET', 'UTF8', '/OUTPUTCHARSET', 'UTF8') +
    @($defines.GetEnumerator() | ForEach-Object { "/D$($_.Key)=$(Escape-NsisPath $_.Value)" }) + @($template)
Invoke-PackageTool $Nsis $nsisArgs (Join-Path $work 'nsis.log')
Invoke-PackageTool $sevenZip @('t', '-sccUTF-8', $setup) (Join-Path $work 'archive-test.log')
$archiveList = Join-Path $work 'archive-contents.log'
Invoke-PackageTool $sevenZip @('l', '-slt', '-sccUTF-8', $setup) $archiveList
$archiveFiles = @(Get-Content -LiteralPath $archiveList -Encoding UTF8 |
    Where-Object { $_.StartsWith('Path = ') } |
    ForEach-Object { $_.Substring(7) } |
    Where-Object { $_ -ne $setup -and -not $_.StartsWith('$PLUGINSDIR\') })
$expectedFiles = @($manifest.RelativePath) + 'Uninstall.exe'
$archiveChanges = Compare-Object -ReferenceObject $expectedFiles -DifferenceObject $archiveFiles -CaseSensitive
if ($archiveChanges) { throw "安装包实际文件与暂存清单不一致，详见 $archiveList" }
$setupVersion = (Get-Item -LiteralPath $setup).VersionInfo
if ($setupVersion.CompanyName -ne $publisher -or $setupVersion.LegalCopyright -ne $ownership) {
    throw '安装包的归属信息与版本配置不一致'
}

$result = [pscustomobject]@{
    Installer = $setup
    SHA256 = (Get-FileHash -LiteralPath $setup).Hash
    Bytes = (Get-Item -LiteralPath $setup).Length
    FileVersion = $setupVersion.FileVersion
    SourceCommit = $commit
    SourceManifestSHA256 = $sourceHash
    AppName = $app
    Publisher = $publisher
    AppKey = $appKey
    ViewerName = $viewer
    EditorExecutable = $editorExe
    ConsoleExecutable = $consoleExe
    ViewerExecutable = $viewerExe
    InstallDirectory = Join-Path ([Environment]::GetFolderPath('ProgramFiles')) $app
    PayloadFiles = $manifest.Count
}
$result | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $work 'package-result.json') -Encoding UTF8
$result
