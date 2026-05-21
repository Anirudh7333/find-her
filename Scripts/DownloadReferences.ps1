# ============================================================
# Find Her — Reference Image Downloader
# ============================================================
# SETUP:
#   1. Get a free Unsplash API key at https://unsplash.com/developers
#   2. Get a free Pexels API key at https://www.pexels.com/api/
#   3. Run:  .\DownloadReferences.ps1 -UnsplashKey "YOUR_KEY" -PexelsKey "YOUR_KEY"
# ============================================================

param(
    [Parameter(Mandatory=$true)]
    [string]$UnsplashKey,

    [Parameter(Mandatory=$true)]
    [string]$PexelsKey,

    [int]$ImagesPerQuery = 15,

    [string]$OutputRoot = "..\References"
)

$ErrorActionPreference = "Stop"
$OutputRoot = Resolve-Path $OutputRoot

function Download-Unsplash {
    param([string]$Query, [string]$Folder, [int]$Count)

    $dir = Join-Path $OutputRoot $Folder
    New-Item -ItemType Directory -Force -Path $dir | Out-Null

    $page = 1
    $downloaded = 0
    $perPage = [Math]::Min($Count, 30)

    while ($downloaded -lt $Count) {
        $url = "https://api.unsplash.com/search/photos?query=$([Uri]::EscapeDataString($Query))&per_page=$perPage&page=$page&orientation=landscape"
        $headers = @{ Authorization = "Client-ID $UnsplashKey" }
        $resp = Invoke-RestMethod -Uri $url -Headers $headers -Method Get

        if ($resp.results.Count -eq 0) { break }

        foreach ($photo in $resp.results) {
            if ($downloaded -ge $Count) { break }
            $imgUrl  = $photo.urls.regular
            $imgId   = $photo.id
            $outFile = Join-Path $dir "unsplash_${imgId}.jpg"
            if (-not (Test-Path $outFile)) {
                try {
                    Invoke-WebRequest -Uri $imgUrl -OutFile $outFile -UseBasicParsing | Out-Null
                    Write-Host "  [Unsplash] $Query -> $imgId"
                    $downloaded++
                } catch {
                    Write-Warning "  Failed: $imgUrl"
                }
            } else {
                $downloaded++
            }
        }
        $page++
    }
}

function Download-Pexels {
    param([string]$Query, [string]$Folder, [int]$Count)

    $dir = Join-Path $OutputRoot $Folder
    New-Item -ItemType Directory -Force -Path $dir | Out-Null

    $page = 1
    $downloaded = 0
    $perPage = [Math]::Min($Count, 40)

    while ($downloaded -lt $Count) {
        $url = "https://api.pexels.com/v1/search?query=$([Uri]::EscapeDataString($Query))&per_page=$perPage&page=$page"
        $headers = @{ Authorization = $PexelsKey }
        $resp = Invoke-RestMethod -Uri $url -Headers $headers -Method Get

        if ($resp.photos.Count -eq 0) { break }

        foreach ($photo in $resp.photos) {
            if ($downloaded -ge $Count) { break }
            $imgUrl  = $photo.src.large
            $imgId   = $photo.id
            $outFile = Join-Path $dir "pexels_${imgId}.jpg"
            if (-not (Test-Path $outFile)) {
                try {
                    Invoke-WebRequest -Uri $imgUrl -OutFile $outFile -UseBasicParsing | Out-Null
                    Write-Host "  [Pexels]   $Query -> $imgId"
                    $downloaded++
                } catch {
                    Write-Warning "  Failed: $imgUrl"
                }
            } else {
                $downloaded++
            }
        }
        $page++
    }
}

# ============================================================
# DOWNLOAD JOBS
# ============================================================

Write-Host "`n=== Find Her Reference Image Downloader ===" -ForegroundColor Cyan
Write-Host "Output: $OutputRoot`n"

# --- 01: City Environment ---
Write-Host "[01] City Environment" -ForegroundColor Yellow
Download-Unsplash -Query "Tokyo night street" -Folder "01_City_Environment" -Count $ImagesPerQuery
Download-Unsplash -Query "rainy city neon lights" -Folder "01_City_Environment" -Count $ImagesPerQuery
Download-Pexels   -Query "city alley night" -Folder "01_City_Environment" -Count $ImagesPerQuery
Download-Pexels   -Query "rooftop city view" -Folder "01_City_Environment" -Count $ImagesPerQuery

# --- 02: Character Women ---
Write-Host "[02] Character Women" -ForegroundColor Yellow
Download-Unsplash -Query "young woman portrait natural light" -Folder "02_Character_Women" -Count $ImagesPerQuery
Download-Unsplash -Query "beautiful woman city street" -Folder "02_Character_Women" -Count $ImagesPerQuery
Download-Pexels   -Query "woman portrait closeup" -Folder "02_Character_Women" -Count $ImagesPerQuery

# --- 03: Character Player ---
Write-Host "[03] Character Player" -ForegroundColor Yellow
Download-Unsplash -Query "athletic young man running city" -Folder "03_Character_Player" -Count $ImagesPerQuery
Download-Unsplash -Query "man running street urban" -Folder "03_Character_Player" -Count $ImagesPerQuery
Download-Pexels   -Query "parkour urban" -Folder "03_Character_Player" -Count $ImagesPerQuery

# --- 04: Concept Art ---
Write-Host "[04] Concept Art / Neo-Noir" -ForegroundColor Yellow
Download-Unsplash -Query "cyberpunk city concept art" -Folder "04_Concept_Art_NeoNoir" -Count $ImagesPerQuery
Download-Unsplash -Query "neo noir alley moody" -Folder "04_Concept_Art_NeoNoir" -Count $ImagesPerQuery

# --- 05: Lighting Mood ---
Write-Host "[05] Lighting Mood" -ForegroundColor Yellow
Download-Unsplash -Query "neon reflection wet street" -Folder "05_Lighting_Mood" -Count $ImagesPerQuery
Download-Unsplash -Query "dramatic city fog night" -Folder "05_Lighting_Mood" -Count $ImagesPerQuery
Download-Pexels   -Query "crowded market night" -Folder "05_Lighting_Mood" -Count $ImagesPerQuery

# ============================================================
# SUMMARY
# ============================================================
$totalFiles = (Get-ChildItem $OutputRoot -Recurse -Filter "*.jpg").Count
Write-Host "`nDone! $totalFiles images downloaded to $OutputRoot" -ForegroundColor Green
Write-Host ""
Write-Host "Manual sources (no API — download manually):" -ForegroundColor Magenta
Write-Host "  ArtStation: https://www.artstation.com/search?q=neo-noir+city"
Write-Host "  ArtStation: https://www.artstation.com/search?q=metahuman+character"
Write-Host "  Pinterest:  https://www.pinterest.com/search/pins/?q=cyberpunk+realism"
Write-Host "  Pinterest:  https://www.pinterest.com/search/pins/?q=mirrors+edge+environment"
Write-Host "  Save manually to: References\_DOWNLOADS\"
