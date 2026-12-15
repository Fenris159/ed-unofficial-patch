# Run in a trusted ED-UP checkout in an interactive PowerShell terminal with Python and gh.
# -VerifyOnly downloads and verifies without signing or uploading. Nothing publishes the draft.
param([switch]$VerifyOnly)
$ErrorActionPreference = 'Stop'
$repo = 'characterecho-sean/ed-unofficial-patch'
$tag = 'v0.25.1-rc.1'
$commit = '13a15778eb585f9b12739c5c280bd0a818cdd021'
$releaseId = '483833212'
$manifests = @('ed-up-manifest-v3.json', 'ed-up-manifest-v2.json', 'ed-up-manifest.json')
$signatures = @($manifests | ForEach-Object { "$_.sig" })
$expected = @{
    'SHA256SUMS' = '4b562e0c14d196a38a7c7c216172ecfeab5f6d58a60f547548ee6e6d22836eed'
    'ed-up-0.25.1-rc.1.zip' = '3814512f78e25d3cd664b1dbee15777544c0e4451a458320407d893b869bebba'
    'ed-up-core-0.25.1-rc.1.zip' = '193dc164b2a74fe9aa80a1e684871a88d5ceb9d7cea9992630a284198dd375ee'
    'ed-up-dlss-1702dbc519f23902.zip' = 'edd606353f0e9847f0f32d8ef76098914812a689a8433492c807079efa23d6ed'
    'ed-up-edhm-1025572360e10e19.zip' = '21e819ca6d308e8a6dd51eba883cda0ba64db420213e72bed73e9eed37be3419'
    'ed-up-edhm-source-0.1.9.tar.gz' = '73104ca8f7a43763c9433a7983ccff688bf9b72cf9646ab7b48b039e3175adb5'
    'ed-up-fsr4-542cd382ea102227.zip' = 'e6939947d0ac49a2e4e172b754f41b4588dd5d71101577033e9044bd34213e4f'
    'ed-up-launcher-linux-0.25.1-rc.1.zip' = 'e86261b1c26fc21a6cb8e77f457bc812e4a2a30ed670831a74ed7de0a7528338'
    'ed-up-launcher.exe' = '68c41f4ba9dd6f73d3221af2e1feac5ab28c734cb74b2478faac5e51c34ccda6'
    'ed-up-manifest-v2.json' = '654b43c40fec3df4d28a9af9b050308753022422fc0e363dd125ace4802444a2'
    'ed-up-manifest-v3.json' = '9ccefcae915ddf4514a0030b2a5c98a15c1665036b2068bc7d8b4454ddf56c70'
    'ed-up-manifest.json' = 'aa1c6caf667fbb46bc13b64c6837989f8ebe6400a0af12e840e6348cfc7a4b73'
    'ed-up-xess-6d2be4d1a48f94fe.zip' = '6272d229abfe20b0eca8d674f16efd5d3e247fb3b0dd333cdd2c58285879d2a0'
    'SHA256SUMS-linux' = 'd3e271996b9a71e3d75f3d4893133b97a492163e0993fe47cc75a4895b25102b'
    'ed-up-launcher-linux-0.25.1-rc.1.deb' = 'c1ab9af9bfd1912f83db0c52d2e079502b86b42ea0091824408a862d9ae4644e'
    'ed-up-launcher-linux-0.25.1-rc.1.flatpak' = '370103820fda6ba4c135c9a3d9ee8debb0fb23a90d819851bbd882391999f86b'
}

function Read-CheckedDraft {
    $json = gh api "repos/$repo/releases/$releaseId"
    if ($LASTEXITCODE) { throw 'Cannot read the draft. Check gh authentication and repository access.' }
    $draft = $json | ConvertFrom-Json
    if (!$draft.draft -or !$draft.prerelease -or $draft.tag_name -cne $tag -or $draft.target_commitish -cne $commit) {
        throw 'Release status, tag or target changed. Stop and review the draft.'
    }
    $assets = @{}
    foreach ($asset in $draft.assets) {
        if ($asset.state -ne 'uploaded' -or ($signatures -cnotcontains $asset.name -and !$expected.ContainsKey($asset.name))) {
            throw "Unexpected or incomplete draft asset $($asset.name)"
        }
        $assets[$asset.name] = $asset.digest
    }
    foreach ($name in $expected.Keys) {
        if ($assets[$name] -ne "sha256:$($expected[$name])") { throw "Draft asset missing or changed: $name" }
    }
    return $assets
}

$signer = 'tools/sign_manifest.py'
if ((Get-FileHash $signer).Hash -ne 'ab9784940e662e3354d324d3c9d064d4080bcc88c1049ec40374ccad35ff6a17' -or
    (Get-FileHash 'src/installer/update_keys.h').Hash -ne '975df8f1f357d3647769e596f3a7a9cd6211dd95e83f6f406433ced60da0bb5d') {
    throw 'Use a trusted checkout with the original v0.25.0 signer and public keys.'
}
$assets = Read-CheckedDraft
$folder = Join-Path ([IO.Path]::GetTempPath()) ("edup-$tag-" + [guid]::NewGuid())
Write-Host "Downloading $tag to $folder"
gh release download $tag --repo $repo --dir $folder
if ($LASTEXITCODE) { throw 'Draft download failed.' }
foreach ($name in $expected.Keys) {
    if ((Get-FileHash -LiteralPath (Join-Path $folder $name)).Hash -ne $expected[$name]) { throw "Download mismatch: $name" }
}
python -I -B $signer verify $folder --allow-unsigned
if ($LASTEXITCODE) { throw 'Package verification failed.' }
if ($VerifyOnly) {
    Write-Host 'Package verification passed. No signing or uploads performed.'
    return
}

foreach ($name in $manifests) {
    $file = Join-Path $folder $name
    if (!$assets.ContainsKey("$name.sig")) {
        python -I -B $signer sign $file
        if ($LASTEXITCODE) { throw "Signing failed for $name" }
    }
}
python -I -B $signer verify $folder
if ($LASTEXITCODE) { throw 'Signature verification failed. No uploads performed.' }
$assets = Read-CheckedDraft
foreach ($name in $signatures) {
    $file = Join-Path $folder $name
    if (!$assets.ContainsKey($name)) {
        gh release upload $tag $file --repo $repo
        if ($LASTEXITCODE) { throw "Upload failed for $name. Check the draft before retrying." }
    }
}
$assets = Read-CheckedDraft
foreach ($name in $signatures) {
    $hash = (Get-FileHash -LiteralPath (Join-Path $folder $name)).Hash
    if ($assets[$name] -ne "sha256:$hash") { throw "Remote signature mismatch: $name" }
}
Write-Host 'All three signatures verified and uploaded. The prerelease is still a draft.'
