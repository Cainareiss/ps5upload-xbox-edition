param(
  [ValidateSet('Debug', 'Release')][string]$Configuration = 'Release'
)

$project = Join-Path $PSScriptRoot 'PS5UploadPlayXbox\PS5UploadPlayXbox.vcxproj'
& msbuild $project "/p:Configuration=$Configuration" '/p:Platform=x64' '/p:GenerateAppxPackageOnBuild=true' '/p:AppxBundle=Never'
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
Write-Host 'MSIX/AppX criado em PS5UploadPlayXbox\AppPackages.'
