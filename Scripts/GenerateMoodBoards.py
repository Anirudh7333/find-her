"""
Find Her — Mood Board Generator
Downloads reference images and generates six PDF mood boards + Art Bible + CSV.
"""

import os
import csv
import time
import requests
import io
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont
from reportlab.lib.pagesizes import A3, A4, landscape
from reportlab.lib import colors
from reportlab.lib.units import mm, inch
from reportlab.platypus import (
    SimpleDocTemplate, Paragraph, Spacer, Table, TableStyle,
    HRFlowable, PageBreak, Image as RLImage, KeepTogether
)
from reportlab.lib.styles import getSampleStyleSheet, ParagraphStyle
from reportlab.lib.enums import TA_CENTER, TA_LEFT
from reportlab.platypus.flowables import Flowable
from reportlab.pdfgen import canvas

# ============================================================
# PATHS
# ============================================================
BASE = Path(__file__).parent.parent
REF  = BASE / "References"
OUT  = BASE / "References"

# ============================================================
# IMAGE DATABASE — All six boards
# ============================================================

BOARDS = {
    "A": {
        "title": "BOARD A — CITY ENVIRONMENT",
        "subtitle": "Shibuya · Hong Kong · Tokyo · New York",
        "folder": "01_City_Environment",
        "color": "#1A1A2E",
        "accent": "#E94560",
        "images": [
            ("https://images.unsplash.com/photo-1741920852881-5284c70305bd?w=800&q=80&fm=jpg&auto=format&fit=crop", "Shibuya crossing night", "Unsplash License"),
            ("https://images.unsplash.com/photo-1741850826368-12d515927617?w=800&q=80&fm=jpg&auto=format&fit=crop", "Shibuya — crowd at night", "Unsplash License"),
            ("https://images.unsplash.com/photo-1749916884078-e8359b2adcdd?w=800&q=80&fm=jpg&auto=format&fit=crop", "Shibuya aerial view night", "Unsplash License"),
            ("https://images.unsplash.com/photo-1741684650296-19f452c8814f?w=800&q=80&fm=jpg&auto=format&fit=crop", "Shibuya neon crossing", "Unsplash License"),
            ("https://images.unsplash.com/photo-1644919070369-c0d17244fd88?w=800&q=80&fm=jpg&auto=format&fit=crop", "Wet city neon reflection", "Unsplash License"),
            ("https://images.unsplash.com/photo-1484882829015-6c8e28feec6b?w=800&q=80&fm=jpg&auto=format&fit=crop", "Puddle neon storefront", "Unsplash License"),
            ("https://images.unsplash.com/photo-1758939559006-44df0fca96ec?w=800&q=80&fm=jpg&auto=format&fit=crop", "Rainy night neon blur", "Unsplash License"),
            ("https://images.unsplash.com/photo-1749813482475-3c12a8c4a5bd?w=800&q=80&fm=jpg&auto=format&fit=crop", "Tokyo night street", "Unsplash License"),
            ("https://images.unsplash.com/photo-1750365866509-8e1f1cac473e?w=800&q=80&fm=jpg&auto=format&fit=crop", "Japan city street night", "Unsplash License"),
            ("https://images.unsplash.com/photo-1746150361967-7c20603d25cd?w=800&q=80&fm=jpg&auto=format&fit=crop", "Vibrant Tokyo street", "Unsplash License"),
            ("https://images.unsplash.com/photo-1743328008236-894ce463461e?w=800&q=80&fm=jpg&auto=format&fit=crop", "Busy Tokyo night crowd", "Unsplash License"),
            ("https://images.unsplash.com/photo-1745508823954-f478efc8b731?w=800&q=80&fm=jpg&auto=format&fit=crop", "Tokyo neon lights street", "Unsplash License"),
            ("https://images.unsplash.com/photo-1755308482593-f733b46e15ff?w=800&q=80&fm=jpg&auto=format&fit=crop", "Ikebukuro night street", "Unsplash License"),
            ("https://images.unsplash.com/photo-1742302954292-1f903368084e?w=800&q=80&fm=jpg&auto=format&fit=crop", "Shinbashi night scene", "Unsplash License"),
            ("https://images.unsplash.com/photo-1747330721960-681faaf7a92a?w=800&q=80&fm=jpg&auto=format&fit=crop", "Shinjuku neon alley", "Unsplash License"),
            ("https://images.unsplash.com/photo-1756427680913-7f02e8bb9a5b?w=800&q=80&fm=jpg&auto=format&fit=crop", "Wet pavement reflections", "Unsplash License"),
            ("https://images.unsplash.com/photo-1671877256664-259292ead848?w=800&q=80&fm=jpg&auto=format&fit=crop", "Tokyo neon city night", "Unsplash License"),
            ("https://images.unsplash.com/photo-1742668351826-fc66a682aedf?w=800&q=80&fm=jpg&auto=format&fit=crop", "Rainy neon blur night", "Unsplash License"),
            ("https://images.unsplash.com/photo-1723665769801-a208d0928658?w=800&q=80&fm=jpg&auto=format&fit=crop", "NY fire escape brick", "Unsplash License"),
            ("https://images.unsplash.com/photo-1695403417722-d8ef90e4aba5?w=800&q=80&fm=jpg&auto=format&fit=crop", "NY fire escape building", "Unsplash License"),
            ("https://images.pexels.com/photos/20779994/pexels-photo-20779994.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "HK street after rain", "Pexels License"),
            ("https://images.pexels.com/photos/30099320/pexels-photo-30099320.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Tokyo neon at night", "Pexels License"),
            ("https://images.pexels.com/photos/32670989/pexels-photo-32670989.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Tokyo street neon signs", "Pexels License"),
            ("https://images.pexels.com/photos/30989668/pexels-photo-30989668.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Tokyo neon lights", "Pexels License"),
            ("https://images.pexels.com/photos/31305406/pexels-photo-31305406.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Tokyo night neon scene", "Pexels License"),
            ("https://images.pexels.com/photos/31002084/pexels-photo-31002084.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Tokyo alleyway neon", "Pexels License"),
            ("https://images.pexels.com/photos/30176355/pexels-photo-30176355.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Kabukicho street night", "Pexels License"),
            ("https://images.pexels.com/photos/31419158/pexels-photo-31419158.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Quiet Tokyo night", "Pexels License"),
            ("https://images.pexels.com/photos/3532924/pexels-photo-3532924.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Tokyo Japan night", "Pexels License"),
            ("https://images.pexels.com/photos/31130312/pexels-photo-31130312.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Akihabara Tokyo night", "Pexels License"),
            ("https://images.pexels.com/photos/31258215/pexels-photo-31258215.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Tokyo night trains", "Pexels License"),
            ("https://images.pexels.com/photos/34707190/pexels-photo-34707190.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Tokyo neon scene", "Pexels License"),
        ]
    },
    "B": {
        "title": "BOARD B — THE BOY (Player Character)",
        "subtitle": "Athletic · Urban · Hoodie · Runner · Parkour",
        "folder": "03_Character_Player",
        "color": "#0D0D0D",
        "accent": "#F5A623",
        "images": [
            ("https://images.unsplash.com/photo-1733322987309-a636b15d1c29?w=800&q=80&fm=jpg&auto=format&fit=crop", "Young man hoodie hands on hips", "Unsplash License"),
            ("https://images.unsplash.com/photo-1730163919445-e1ee1409e1ae?w=800&q=80&fm=jpg&auto=format&fit=crop", "Man in hoodie B&W street", "Unsplash License"),
            ("https://images.unsplash.com/photo-1654022427799-db346099204b?w=800&q=80&fm=jpg&auto=format&fit=crop", "Hoodie man on street", "Unsplash License"),
            ("https://images.unsplash.com/photo-1742268582641-7dbe0ea10c82?w=800&q=80&fm=jpg&auto=format&fit=crop", "Man hoodie crowded city", "Unsplash License"),
            ("https://images.unsplash.com/photo-1634853166008-2c9e90321c92?w=800&q=80&fm=jpg&auto=format&fit=crop", "Black hoodie white sneakers", "Unsplash License"),
            ("https://images.pexels.com/photos/2524747/pexels-photo-2524747.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Male runner urban street", "Pexels License"),
            ("https://images.unsplash.com/photo-1732039930297-d803a894fd8f?w=800&q=80&fm=jpg&auto=format&fit=crop", "Person running street blurred", "Unsplash License"),
            ("https://images.unsplash.com/photo-1758506971986-b0d0edebd8d5?w=800&q=80&fm=jpg&auto=format&fit=crop", "Man running city blur", "Unsplash License"),
            ("https://images.pexels.com/photos/17281224/pexels-photo-17281224.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Young man hoodie outdoors", "Pexels License"),
            ("https://images.pexels.com/photos/15598515/pexels-photo-15598515.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Young man gray hoodie", "Pexels License"),
            ("https://images.pexels.com/photos/32430590/pexels-photo-32430590.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Urban fashion young man", "Pexels License"),
            ("https://images.unsplash.com/photo-1558023745-ee483ace4c11?w=800&q=80&fm=jpg&auto=format&fit=crop", "City night orange blue sky", "Unsplash License"),
            ("https://images.unsplash.com/photo-1741099385293-8fb6211ad99f?w=800&q=80&fm=jpg&auto=format&fit=crop", "Golden hour city street", "Unsplash License"),
        ]
    },
    "C": {
        "title": "BOARD C — THE GIRLS (Real + Witches)",
        "subtitle": "One Consistent Look · Dark Hair · Urban · Natural Light",
        "folder": "02_Character_Women",
        "color": "#1C0A2E",
        "accent": "#C77DFF",
        "images": [
            ("https://images.pexels.com/photos/14758778/pexels-photo-14758778.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Dark hair portrait natural light", "Pexels License"),
            ("https://images.pexels.com/photos/30747230/pexels-photo-30747230.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Thoughtful woman portrait", "Pexels License"),
            ("https://images.pexels.com/photos/5460442/pexels-photo-5460442.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Woman dark hair cover face", "Pexels License"),
            ("https://images.pexels.com/photos/6451096/pexels-photo-6451096.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Woman long dark hair eyes closed", "Pexels License"),
            ("https://images.pexels.com/photos/7859847/pexels-photo-7859847.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Woman elegant jewelry portrait", "Pexels License"),
            ("https://images.pexels.com/photos/5222215/pexels-photo-5222215.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Intense gaze flowing hair", "Pexels License"),
            ("https://images.pexels.com/photos/12062664/pexels-photo-12062664.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Studio long black hair portrait", "Pexels License"),
            ("https://images.pexels.com/photos/9906498/pexels-photo-9906498.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Brunette natural light close up", "Pexels License"),
            ("https://images.pexels.com/photos/14548008/pexels-photo-14548008.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Dark dress jewelry portrait", "Pexels License"),
            ("https://images.pexels.com/photos/20066289/pexels-photo-20066289/free-photo-of-portrait-of-woman.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Warm indoor lighting portrait", "Pexels License"),
            ("https://images.pexels.com/photos/10176350/pexels-photo-10176350.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Captivating eyes close up", "Pexels License"),
            ("https://images.pexels.com/photos/4537561/pexels-photo-4537561.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Red lips brunette trendy", "Pexels License"),
            ("https://images.pexels.com/photos/7776338/pexels-photo-7776338.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Hair over face B&W portrait", "Pexels License"),
            ("https://images.pexels.com/photos/14014822/pexels-photo-14014822.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Fashion tousled hair portrait", "Pexels License"),
            ("https://images.pexels.com/photos/10788817/pexels-photo-10788817.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Thoughtful expression tousled hair", "Pexels License"),
            ("https://images.pexels.com/photos/7859848/pexels-photo-7859848.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Long black hair piercing eyes", "Pexels License"),
            ("https://images.pexels.com/photos/7971238/pexels-photo-7971238.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Expressive eyes blowing hair", "Pexels License"),
            ("https://images.unsplash.com/photo-1506863530036-1efeddceb993?w=800&q=80&fm=jpg&auto=format&fit=crop", "Grayscale portrait necklace", "Unsplash License"),
            ("https://images.unsplash.com/photo-1515138692129-197a2c608cfd?w=800&q=80&fm=jpg&auto=format&fit=crop", "Face on black background", "Unsplash License"),
            ("https://images.unsplash.com/photo-1622427479715-4f2b1f320707?w=800&q=80&fm=jpg&auto=format&fit=crop", "Woman black long sleeve", "Unsplash License"),
            ("https://images.unsplash.com/photo-1675726205553-4e348f24da2c?w=800&q=80&fm=jpg&auto=format&fit=crop", "Woman black shawl portrait", "Unsplash License"),
            ("https://images.unsplash.com/photo-1532170579297-281918c8ae72?w=800&q=80&fm=jpg&auto=format&fit=crop", "Woman black V-neck street", "Unsplash License"),
            ("https://images.unsplash.com/photo-1516117525866-d85459db7457?w=800&q=80&fm=jpg&auto=format&fit=crop", "Woman silver frame glasses", "Unsplash License"),
            ("https://images.unsplash.com/photo-1616840420121-7ad8ed885f11?w=800&q=80&fm=jpg&auto=format&fit=crop", "Grayscale face portrait", "Unsplash License"),
            ("https://images.unsplash.com/photo-1601117830731-1a36c879f666?w=800&q=80&fm=jpg&auto=format&fit=crop", "Woman black crew neck", "Unsplash License"),
            ("https://images.pexels.com/photos/18303010/pexels-photo-18303010/free-photo-of-portrait-of-brunette-woman.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Moody outdoor dark makeup", "Pexels License"),
            ("https://images.pexels.com/photos/20041111/pexels-photo-20041111/free-photo-of-portrait-of-woman-with-black-hair.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Urban textured wall portrait", "Pexels License"),
        ]
    },
    "D": {
        "title": "BOARD D — WITCH SUPERNATURAL EFFECTS",
        "subtitle": "Black Smoke · Eye Glow · Shadow · Dark Fantasy VFX",
        "folder": "04_Concept_Art_NeoNoir",
        "color": "#0A0A0A",
        "accent": "#39FF14",
        "images": [
            ("https://images.unsplash.com/photo-1556388275-bb5585725aca?w=800&q=80&fm=jpg&auto=format&fit=crop", "White smoke ethereal wispy", "Unsplash License"),
            ("https://images.unsplash.com/photo-1602410086232-0cdfb78b434f?w=800&q=80&fm=jpg&auto=format&fit=crop", "Smoke from wood", "Unsplash License"),
            ("https://images.unsplash.com/photo-1547070451-ce386c65160a?w=800&q=80&fm=jpg&auto=format&fit=crop", "Smoke digital wallpaper", "Unsplash License"),
            ("https://images.unsplash.com/photo-1547070451-e3857a8ea62a?w=800&q=80&fm=jpg&auto=format&fit=crop", "Blue smoke illustration", "Unsplash License"),
            ("https://images.unsplash.com/photo-1536405416754-3bcd4fb38128?w=800&q=80&fm=jpg&auto=format&fit=crop", "Smoke on black background", "Unsplash License"),
            ("https://images.unsplash.com/photo-1536405528985-0ab8ba47f25e?w=800&q=80&fm=jpg&auto=format&fit=crop", "Smoke swirling dark", "Unsplash License"),
            ("https://images.unsplash.com/photo-1483982258113-b72862e6cff6?w=800&q=80&fm=jpg&auto=format&fit=crop", "Dark fantasy forest", "Unsplash License"),
            ("https://images.unsplash.com/photo-1514539079130-25950c84af65?w=800&q=80&fm=jpg&auto=format&fit=crop", "Castle with mist fog", "Unsplash License"),
            ("https://images.unsplash.com/photo-1476370648495-3533f64427a2?w=800&q=80&fm=jpg&auto=format&fit=crop", "Skull figurine dark", "Unsplash License"),
            ("https://images.unsplash.com/photo-1519074069444-1ba4fff66d16?w=800&q=80&fm=jpg&auto=format&fit=crop", "Torch in dark building", "Unsplash License"),
            ("https://images.unsplash.com/photo-1534447677768-be436bb09401?w=800&q=80&fm=jpg&auto=format&fit=crop", "Black sailing ship dark digital", "Unsplash License"),
            ("https://images.unsplash.com/photo-1616684553549-d8c5873a1876?w=800&q=80&fm=jpg&auto=format&fit=crop", "Dark clouds dramatic sky", "Unsplash License"),
            ("https://images.unsplash.com/photo-1598760122223-45f0f18a1bbd?w=800&q=80&fm=jpg&auto=format&fit=crop", "Blue white clouds painting", "Unsplash License"),
            ("https://images.pexels.com/photos/28752121/pexels-photo-28752121.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Dramatic night fashion moody", "Pexels License"),
            ("https://images.pexels.com/photos/7859847/pexels-photo-7859847.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Dark portrait supernatural", "Pexels License"),
            ("https://images.unsplash.com/photo-1741884923786-6508e5206f6e?w=800&q=80&fm=jpg&auto=format&fit=crop", "Woman dramatic shadows lighting", "Unsplash License"),
            ("https://images.unsplash.com/photo-1760165276068-22913e126b24?w=800&q=80&fm=jpg&auto=format&fit=crop", "Rainy neon Osaka moody", "Unsplash License"),
            ("https://images.unsplash.com/photo-1505635552518-3448ff116af3?w=800&q=80&fm=jpg&auto=format&fit=crop", "Dark path grayscale trees", "Unsplash License"),
        ]
    },
    "E": {
        "title": "BOARD E — LIGHTING & MOOD",
        "subtitle": "Teal/Orange · Golden Hour · Rainy Neon Noir · Cinematic",
        "folder": "05_Lighting_Mood",
        "color": "#0D1117",
        "accent": "#00B4D8",
        "images": [
            ("https://images.unsplash.com/photo-1558023745-ee483ace4c11?w=800&q=80&fm=jpg&auto=format&fit=crop", "City night teal orange sky", "Unsplash License"),
            ("https://images.unsplash.com/photo-1612198619563-a3a31fd47e6d?w=800&q=80&fm=jpg&auto=format&fit=crop", "Orange blue sunset sky", "Unsplash License"),
            ("https://images.pexels.com/photos/844297/pexels-photo-844297.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Red clouds blue sunset sky", "Pexels License / CC0"),
            ("https://images.pexels.com/photos/29718908/pexels-photo-29718908.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Teal lit street night Dhaka", "Pexels License / CC0"),
            ("https://images.unsplash.com/photo-1765718826790-909aa08ac771?w=800&q=80&fm=jpg&auto=format&fit=crop", "Moscow night cityscape", "Unsplash License"),
            ("https://images.unsplash.com/photo-1741099385293-8fb6211ad99f?w=800&q=80&fm=jpg&auto=format&fit=crop", "Golden hour city street", "Unsplash License"),
            ("https://images.unsplash.com/photo-1572365722520-9e77ce9cf978?w=800&q=80&fm=jpg&auto=format&fit=crop", "Street post golden hour", "Unsplash License"),
            ("https://images.pexels.com/photos/8218/pexels-photo.jpg?cs=srgb&dl=image.jpg&fm=jpg", "NYC golden hour", "Pexels License / CC0"),
            ("https://images.pexels.com/photos/2216275/pexels-photo-2216275.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Istanbul golden hour buildings", "Pexels License / CC0"),
            ("https://images.pexels.com/photos/4627462/pexels-photo-4627462.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "City sunset view street", "Pexels License / CC0"),
            ("https://images.unsplash.com/photo-1671877256664-259292ead848?w=800&q=80&fm=jpg&auto=format&fit=crop", "Tokyo neon night lighting", "Unsplash License"),
            ("https://images.unsplash.com/photo-1644919070369-c0d17244fd88?w=800&q=80&fm=jpg&auto=format&fit=crop", "Wet neon street night", "Unsplash License"),
            ("https://images.unsplash.com/photo-1760165276068-22913e126b24?w=800&q=80&fm=jpg&auto=format&fit=crop", "Rainy Osaka neon noir", "Unsplash License"),
            ("https://images.pexels.com/photos/18867525/pexels-photo-18867525.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Tokyo night after rain neon", "Pexels License / CC0"),
            ("https://images.pexels.com/photos/28752121/pexels-photo-28752121.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Dramatic night fashion light", "Pexels License / CC0"),
            ("https://images.pexels.com/photos/31373154/pexels-photo-31373154.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Tokyo traffic night vibrant", "Pexels License / CC0"),
            ("https://images.unsplash.com/photo-1761707168127-13f14376cdbd?w=800&q=80&fm=jpg&auto=format&fit=crop", "Toronto cityscape window dusk", "Unsplash License"),
            ("https://images.unsplash.com/photo-1741869218100-42951c3b0568?w=800&q=80&fm=jpg&auto=format&fit=crop", "Abstract geometric minimal blue", "Unsplash License"),
            ("https://images.unsplash.com/photo-1741884923786-6508e5206f6e?w=800&q=80&fm=jpg&auto=format&fit=crop", "Dramatic shadow face lighting", "Unsplash License"),
            ("https://images.pexels.com/photos/3532924/pexels-photo-3532924.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Tokyo street night mood", "Pexels License"),
            ("https://images.unsplash.com/photo-1756427680913-7f02e8bb9a5b?w=800&q=80&fm=jpg&auto=format&fit=crop", "Night reflections wet pavement", "Unsplash License"),
            ("https://images.unsplash.com/photo-1742668351826-fc66a682aedf?w=800&q=80&fm=jpg&auto=format&fit=crop", "Neon blur raindrops night", "Unsplash License"),
        ]
    },
    "F": {
        "title": "BOARD F — UI & MENUS",
        "subtitle": "Minimalist HUD · Detective Board · Neo-Noir Interface",
        "folder": "05_Lighting_Mood",
        "color": "#0A0F1E",
        "accent": "#4CC9F0",
        "images": [
            ("https://images.pexels.com/photos/5253002/pexels-photo-5253002.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Phone UI application icons", "Pexels License / CC0"),
            ("https://images.pexels.com/photos/24709142/pexels-photo-24709142.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Smartphone blank screen mockup", "Pexels License / CC0"),
            ("https://images.unsplash.com/photo-1741869218100-42951c3b0568?w=800&q=80&fm=jpg&auto=format&fit=crop", "Abstract geometric minimal", "Unsplash License"),
            ("https://images.unsplash.com/photo-1741099385293-8fb6211ad99f?w=800&q=80&fm=jpg&auto=format&fit=crop", "Urban minimal architecture", "Unsplash License"),
            ("https://images.unsplash.com/photo-1671877256664-259292ead848?w=800&q=80&fm=jpg&auto=format&fit=crop", "Neon night UI context", "Unsplash License"),
            ("https://images.unsplash.com/photo-1644919070369-c0d17244fd88?w=800&q=80&fm=jpg&auto=format&fit=crop", "Neon reflection UI mood", "Unsplash License"),
            ("https://images.pexels.com/photos/844297/pexels-photo-844297.jpeg?cs=srgb&dl=image.jpg&fm=jpg", "Dramatic sky color palette ref", "Pexels License / CC0"),
            ("https://images.unsplash.com/photo-1761707168127-13f14376cdbd?w=800&q=80&fm=jpg&auto=format&fit=crop", "City window frame UI ref", "Unsplash License"),
        ]
    },
}

# ============================================================
# DOWNLOAD IMAGES
# ============================================================

HEADERS = {
    "User-Agent": "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 "
                  "(KHTML, like Gecko) Chrome/120.0.0.0 Safari/537.36"
}

def download_image(url: str, dest: Path) -> bool:
    if dest.exists():
        return True
    try:
        r = requests.get(url, headers=HEADERS, timeout=20, stream=True)
        if r.status_code == 200:
            content_type = r.headers.get("content-type", "")
            if "image" in content_type or "octet" in content_type:
                dest.write_bytes(r.content)
                return True
        print(f"    HTTP {r.status_code}: {url[:70]}")
        return False
    except Exception as e:
        print(f"    ERROR: {e} | {url[:70]}")
        return False

def download_all():
    print("\n=== Downloading reference images ===")
    results = {}
    for key, board in BOARDS.items():
        folder = REF / board["folder"]
        folder.mkdir(parents=True, exist_ok=True)
        downloaded = []
        for i, (url, desc, lic) in enumerate(board["images"]):
            ext = ".jpg"
            fname = f"{key}_{i+1:02d}.jpg"
            dest = folder / fname
            ok = download_image(url, dest)
            if ok:
                downloaded.append((dest, url, desc, lic))
                print(f"  [{key}] {i+1}/{len(board['images'])} {desc[:40]}")
            time.sleep(0.15)
        results[key] = downloaded
        print(f"  Board {key}: {len(downloaded)}/{len(board['images'])} images")
    return results

# ============================================================
# MOOD BOARD PDF GENERATOR
# ============================================================

COLS = 4
THUMB_W = 185   # points (~65mm)
THUMB_H = 130
PAD     = 8
MARGIN  = 28

def hex_to_rgb(h):
    h = h.lstrip("#")
    return tuple(int(h[i:i+2], 16)/255 for i in (0, 2, 4))

def make_thumbnail(src_path: Path, w: int, h: int) -> Path | None:
    try:
        img = Image.open(src_path).convert("RGB")
        img.thumbnail((w * 3, h * 3), Image.LANCZOS)
        # Center crop
        iw, ih = img.size
        scale = max(w / iw, h / ih)
        nw, nh = int(iw * scale), int(ih * scale)
        img = img.resize((nw, nh), Image.LANCZOS)
        left = (nw - w) // 2
        top  = (nh - h) // 2
        img = img.crop((left, top, left + w, top + h))
        thumb_path = src_path.with_suffix(".thumb.jpg")
        img.save(thumb_path, "JPEG", quality=85)
        return thumb_path
    except Exception as e:
        print(f"    Thumb error: {e}")
        return None

def generate_moodboard_pdf(board_key: str, board: dict, downloaded: list, out_path: Path):
    W, H = landscape(A3)
    c = canvas.Canvas(str(out_path), pagesize=(W, H))

    bg_r, bg_g, bg_b = hex_to_rgb(board["color"])
    ac_r, ac_g, ac_b = hex_to_rgb(board["accent"])

    def draw_title_page():
        c.setFillColorRGB(bg_r, bg_g, bg_b)
        c.rect(0, 0, W, H, fill=1, stroke=0)
        # Accent bar
        c.setFillColorRGB(ac_r, ac_g, ac_b)
        c.rect(0, H * 0.35, W, 6, fill=1, stroke=0)
        # Title
        c.setFillColorRGB(1, 1, 1)
        c.setFont("Helvetica-Bold", 44)
        c.drawCentredString(W / 2, H * 0.55, board["title"])
        c.setFont("Helvetica", 20)
        c.setFillColorRGB(ac_r, ac_g, ac_b)
        c.drawCentredString(W / 2, H * 0.47, board["subtitle"])
        # Meta
        c.setFillColorRGB(0.6, 0.6, 0.6)
        c.setFont("Helvetica", 13)
        c.drawCentredString(W / 2, H * 0.32, f"Find Her — Visual Reference Library  |  {len(downloaded)} images")
        c.showPage()

    draw_title_page()

    # Grid pages
    x0 = MARGIN
    y_start = H - MARGIN - THUMB_H
    x, y = x0, y_start
    col = 0

    for (img_path, url, desc, lic) in downloaded:
        thumb = make_thumbnail(img_path, THUMB_W, THUMB_H)
        if thumb is None:
            continue

        # Dark card background
        c.setFillColorRGB(bg_r + 0.06, bg_g + 0.06, bg_b + 0.06)
        c.roundRect(x - 3, y - 22, THUMB_W + 6, THUMB_H + 25, 4, fill=1, stroke=0)

        # Image
        c.drawImage(str(thumb), x, y, THUMB_W, THUMB_H, preserveAspectRatio=False, mask="auto")

        # Accent line under image
        c.setFillColorRGB(ac_r, ac_g, ac_b)
        c.rect(x, y - 2, THUMB_W, 2, fill=1, stroke=0)

        # Caption
        c.setFillColorRGB(0.8, 0.8, 0.8)
        c.setFont("Helvetica", 7)
        short_desc = desc[:32] + "…" if len(desc) > 32 else desc
        c.drawString(x + 2, y - 14, short_desc)
        c.setFillColorRGB(0.45, 0.45, 0.45)
        c.setFont("Helvetica", 6)
        c.drawString(x + 2, y - 22, lic[:35])

        col += 1
        if col >= COLS:
            col = 0
            x = x0
            y -= THUMB_H + PAD + 30
            if y < MARGIN + 30:
                c.showPage()
                c.setFillColorRGB(bg_r, bg_g, bg_b)
                c.rect(0, 0, W, H, fill=1, stroke=0)
                y = y_start
        else:
            x += THUMB_W + PAD

    # Always draw page background for last page
    c.showPage()
    c.save()
    print(f"  Saved: {out_path.name}")

# ============================================================
# ART BIBLE PDF
# ============================================================

PALETTE = [
    ("#0D0D1A", "Void Black",      "Background, UI overlay"),
    ("#1A1A2E", "Deep Navy",       "Secondary BG, shadows"),
    ("#16213E", "Midnight Blue",   "Environment mid-tone"),
    ("#0F3460", "Abyss Blue",      "Sky, water, glass"),
    ("#E94560", "Witch Red",       "Danger, witch accent, alerts"),
    ("#C77DFF", "Specter Violet",  "Supernatural effects, mana"),
    ("#F5A623", "Chase Amber",     "Player UI, stamina, clues"),
    ("#39FF14", "Neon Slime",      "Witch reveal shimmer, VFX"),
    ("#00B4D8", "Cyan Ghost",      "Holographic UI, ice witch"),
    ("#4CC9F0", "Sky Wire",        "Clean UI elements, links"),
    ("#EDEDED", "Ghost White",     "Headings, critical text"),
    ("#888888", "Ashen Gray",      "Body text, secondary labels"),
]

def generate_art_bible(out_path: Path):
    doc = SimpleDocTemplate(
        str(out_path),
        pagesize=A4,
        topMargin=20*mm, bottomMargin=20*mm,
        leftMargin=20*mm, rightMargin=20*mm,
        title="Find Her — Art Bible",
        author="Find Her Dev Team"
    )
    styles = getSampleStyleSheet()
    story  = []

    def s(name): return styles[name]

    H1 = ParagraphStyle("H1", parent=s("Heading1"), fontSize=22, spaceAfter=6,
                         textColor=colors.HexColor("#E94560"), leading=28)
    H2 = ParagraphStyle("H2", parent=s("Heading2"), fontSize=14, spaceAfter=4,
                         textColor=colors.HexColor("#C77DFF"), leading=18, spaceBefore=12)
    BODY = ParagraphStyle("BODY", parent=s("Normal"), fontSize=9, leading=14,
                           textColor=colors.HexColor("#CCCCCC"), spaceAfter=6)
    MONO = ParagraphStyle("MONO", parent=BODY, fontName="Courier", fontSize=8,
                           textColor=colors.HexColor("#39FF14"), backColor=colors.HexColor("#0D0D1A"),
                           leftIndent=8, rightIndent=8, spaceAfter=2)
    RULE_HEAD = ParagraphStyle("RH", parent=BODY, fontName="Helvetica-Bold",
                                textColor=colors.HexColor("#F5A623"), fontSize=9)

    # ---- Cover ----
    story.append(Spacer(1, 30*mm))
    story.append(Paragraph("FIND HER", H1))
    story.append(Paragraph("Visual Art Bible  —  v0.1  —  2026", BODY))
    story.append(HRFlowable(width="100%", thickness=1, color=colors.HexColor("#E94560")))
    story.append(Spacer(1, 6*mm))
    story.append(Paragraph(
        "This document defines the complete visual language of <i>Find Her</i>: "
        "color palette, lighting philosophy, character silhouettes, environment density, "
        "typography, and VFX direction. Every artist and environment designer should "
        "treat this as the single source of truth.", BODY))
    story.append(PageBreak())

    # ---- 1. Visual Concept ----
    story.append(Paragraph("1. VISUAL CONCEPT", H1))
    story.append(Paragraph(
        "<b>Genre feel:</b> Neo-noir thriller × supernatural horror. The city is alive, "
        "wet, and claustrophobic. The women are beautiful and identical — which makes "
        "them terrifying. The visual language weaponizes familiarity against the player.", BODY))
    story.append(Paragraph(
        "<b>Cinematic references:</b> Blade Runner 2049 (color, rain), "
        "Parasite (claustrophobic urban density), "
        "It Follows (dread through ordinary movement), "
        "Mirror's Edge (readable silhouettes in chaos), "
        "Disco Elysium (expressive faces that betray hidden states).", BODY))
    story.append(Spacer(1, 4*mm))

    # ---- 2. Color Palette ----
    story.append(Paragraph("2. COLOR PALETTE", H1))
    story.append(HRFlowable(width="100%", thickness=0.5, color=colors.HexColor("#333355")))
    story.append(Spacer(1, 3*mm))

    swatch_data = [["Swatch", "Hex", "Name", "Use Case"]]
    for hex_code, name, usage in PALETTE:
        swatch_data.append([hex_code, hex_code, name, usage])

    col_widths = [14*mm, 26*mm, 36*mm, 80*mm]
    t = Table(swatch_data, colWidths=col_widths, repeatRows=1)
    t.setStyle(TableStyle([
        ("BACKGROUND", (0, 0), (-1, 0), colors.HexColor("#1A1A2E")),
        ("TEXTCOLOR", (0, 0), (-1, 0), colors.HexColor("#C77DFF")),
        ("FONTNAME", (0, 0), (-1, 0), "Helvetica-Bold"),
        ("FONTSIZE", (0, 0), (-1, 0), 8),
        ("FONTSIZE", (0, 1), (-1, -1), 8),
        ("TEXTCOLOR", (1, 1), (1, -1), colors.HexColor("#39FF14")),
        ("TEXTCOLOR", (2, 1), (-1, -1), colors.HexColor("#AAAAAA")),
        ("BACKGROUND", (0, 0), (0, 0), colors.HexColor("#0D0D1A")),
        ("ROWBACKGROUNDS", (0, 1), (-1, -1), [colors.HexColor("#111122"), colors.HexColor("#0D0D1A")]),
        ("GRID", (0, 0), (-1, -1), 0.3, colors.HexColor("#333355")),
        ("VALIGN", (0, 0), (-1, -1), "MIDDLE"),
        ("TOPPADDING", (0, 0), (-1, -1), 5),
        ("BOTTOMPADDING", (0, 0), (-1, -1), 5),
    ]))
    # Color the swatch column cells
    for i, (hex_code, name, usage) in enumerate(PALETTE):
        t.setStyle(TableStyle([
            ("BACKGROUND", (0, i+1), (0, i+1), colors.HexColor(hex_code)),
        ]))
    story.append(t)
    story.append(Spacer(1, 6*mm))

    story.append(Paragraph("<b>Color Grading Rule:</b> All scenes use a teal-shadow / amber-highlight split. "
        "Shadows push toward #0F3460 (Abyss Blue). Midtones are neutral. Highlights warm toward "
        "#F5A623 (Chase Amber) or cool toward #4CC9F0 (Sky Wire) depending on scene danger level. "
        "Witch presence adds #C77DFF (Specter Violet) into the ambient.", BODY))

    # ---- 3. Lighting Rules ----
    story.append(PageBreak())
    story.append(Paragraph("3. LIGHTING RULES", H1))
    story.append(HRFlowable(width="100%", thickness=0.5, color=colors.HexColor("#333355")))

    rules = [
        ("Rule 1 — Three-Point Lumen Setup",
         "Key light: sodium vapor warm (#F5A623, intensity 3.0 lux). "
         "Fill: neon cyan/magenta bounce from environment signs (intensity 0.8). "
         "Rim: cool blue moonlight (#00B4D8, intensity 0.5). "
         "Never fully lit — always at least 40% of the player in shadow."),
        ("Rule 2 — Rain Multiplies Everything",
         "Every outdoor surface must have a wet material layer (roughness 0.05–0.15). "
         "Puddles act as secondary lights — reflect all neon sources. "
         "Rain VFX (Niagara) always active outdoors at intensity ≥ 0.3."),
        ("Rule 3 — The Girls Are Always Lit",
         "Women characters receive a dedicated invisible directional light that "
         "ensures their face is always legible. This makes them stand out in crowds — "
         "beautiful and impossible to ignore. It is diegetically unexplained. "
         "This is intentional and slightly uncanny."),
        ("Rule 4 — Witch Reveal Lighting",
         "When a witch's true form flickers visible (0.3s window), "
         "her key light color shifts from warm (#F5A623) to spectral green (#39FF14). "
         "This is achieved via a per-character dynamic light color material parameter."),
        ("Rule 5 — No White Lights",
         "Pure white (>6500K) light sources are banned except as starbursts "
         "from distant car headlights. Every practical light source is colored."),
        ("Rule 6 — Lumen + Hardware RT",
         "All GI via Lumen. All reflections via Lumen. Hardware RT on for "
         "contact shadows and accurate reflections on glass/water. VSM at "
         "SMRT 8 rays. No baked lighting anywhere — the city changes."),
    ]
    for title, body in rules:
        story.append(Paragraph(title, RULE_HEAD))
        story.append(Paragraph(body, BODY))
        story.append(Spacer(1, 2*mm))

    # ---- 4. Character Silhouettes ----
    story.append(PageBreak())
    story.append(Paragraph("4. CHARACTER SILHOUETTES", H1))
    story.append(HRFlowable(width="100%", thickness=0.5, color=colors.HexColor("#333355")))
    story.append(Spacer(1, 3*mm))

    chars = [
        ("THE BOY (Player)", [
            "Height: 180cm. Lean athletic build — not muscular, built for speed.",
            "Silhouette keyword: diagonal energy. Always mid-motion or ready-to-sprint.",
            "Outfit: dark hoodie (navy #1A1A2E), joggers, low-profile sneakers.",
            "Key distinguisher from crowd: he is always slightly hunched, head down, evasive.",
            "Camera: always 3rd person, slightly low angle to make player feel tall and fast.",
        ]),
        ("THE WOMEN (All Six)", [
            "Height: 168cm. Slim, graceful, unhurried — they never appear to rush.",
            "Silhouette keyword: vertical calm. Upright, composed, eerily still while walking.",
            "Outfit: identical white blouse, dark trousers, hair down (dark, mid-length).",
            "The sameness IS the horror — six women, same face, same clothes, same walk.",
            "All MetaHuman instances share one base mesh. Only micro-expressions differ.",
        ]),
        ("THE REAL GIRL (Behavioral Tells Only)", [
            "Same visual silhouette as all women — no costume difference.",
            "Her 3 tells are behavioral, not visual: (1) she avoids eye contact, "
             "(2) she has a tiny hesitation before cornering, (3) she never faces the player directly.",
            "These tells are surfaced as optional clue pickups — player must earn knowledge.",
        ]),
        ("WITCH REVEAL (VFX Only, No Mesh Change)", [
            "During 0.3s reveal window: Niagara crack-light system overlays her face.",
            "Visible: glowing eye sockets (#39FF14), cheek fracture lines, "
             "black smoke wisping from fingertips.",
            "Post-reveal: immediately returns to normal woman appearance.",
            "Design rule: reveal window must feel like a glitch, not a cutscene.",
        ]),
    ]
    for char_name, points in chars:
        story.append(Paragraph(char_name, H2))
        for pt in points:
            story.append(Paragraph(f"• {pt}", BODY))
        story.append(Spacer(1, 2*mm))

    # ---- 5. Environment Density ----
    story.append(PageBreak())
    story.append(Paragraph("5. ENVIRONMENT DENSITY", H1))
    story.append(HRFlowable(width="100%", thickness=0.5, color=colors.HexColor("#333355")))
    story.append(Spacer(1, 3*mm))

    story.append(Paragraph(
        "The city must feel oppressively dense — the crowd is the witch's camouflage, "
        "and the alleyways are the player's escape routes. Every zone has a density class:", BODY))

    density_data = [
        ["Zone Type", "NPC Density", "Light Level", "Escape Routes", "Witch Visibility"],
        ["Main Boulevard",  "High (40–80)",   "Bright neon",   "Low (2 exits)",  "Low — hard to track"],
        ["Side Alley",      "Low (2–6)",       "Dark, 1 light", "High (4+ exits)","High — isolated"],
        ["Market / Bazaar", "Very High (80+)", "Warm chaos",    "Medium",          "Very low — chaos"],
        ["Rooftop",         "None",            "Moonlight only","Low (1–2)",       "Very high — exposed"],
        ["Underground",     "Low (5–15)",      "Flickering",    "Medium",          "Medium — shadows help"],
    ]
    dt = Table(density_data, colWidths=[34*mm, 26*mm, 28*mm, 26*mm, 40*mm], repeatRows=1)
    dt.setStyle(TableStyle([
        ("BACKGROUND", (0, 0), (-1, 0), colors.HexColor("#0F3460")),
        ("TEXTCOLOR", (0, 0), (-1, 0), colors.HexColor("#4CC9F0")),
        ("FONTNAME", (0, 0), (-1, 0), "Helvetica-Bold"),
        ("FONTSIZE", (0, 0), (-1, -1), 8),
        ("TEXTCOLOR", (0, 1), (-1, -1), colors.HexColor("#BBBBBB")),
        ("ROWBACKGROUNDS", (0, 1), (-1, -1), [colors.HexColor("#111133"), colors.HexColor("#0D0D1A")]),
        ("GRID", (0, 0), (-1, -1), 0.3, colors.HexColor("#333355")),
        ("VALIGN", (0, 0), (-1, -1), "MIDDLE"),
        ("TOPPADDING", (0, 0), (-1, -1), 5),
        ("BOTTOMPADDING", (0, 0), (-1, -1), 5),
    ]))
    story.append(dt)
    story.append(Spacer(1, 4*mm))

    story.append(Paragraph("<b>Foliage & Props Rule:</b> Nanite on all static props. "
        "Minimum 3 layers of depth in every shot: foreground clutter (fire escapes, power lines, "
        "signs), midground (NPCs, player, women), background (lit building faces, fog). "
        "No clean sight lines longer than 40 meters at street level.", BODY))

    # ---- 6. Typography ----
    story.append(PageBreak())
    story.append(Paragraph("6. TYPOGRAPHY", H1))
    story.append(HRFlowable(width="100%", thickness=0.5, color=colors.HexColor("#333355")))
    story.append(Spacer(1, 3*mm))

    fonts = [
        ("Display / Title", "Bebas Neue", "Bold, condensed. Used for chapter titles, game title.", "#EDEDED on dark"),
        ("UI Labels / HUD",  "Inter (SemiBold)", "Clean geometric sans. Clue counter, stamina, threat indicator.", "#F5A623 on dark"),
        ("Clue Text / Evidence", "Courier Prime", "Monospace typewriter feel. Clue card text, accusation screen.", "#EDEDED on #0D0D1A"),
        ("Witch Reveal Text", "custom distorted (Noise modifier)", "Glitched letterforms for supernatural UI moments.", "#39FF14 flicker"),
        ("Diegetic (in-world signs)", "Mix of Japanese/Korean/Latin fonts", "Realistic urban signage. Use Noto Sans JP + HK.", "Environment-matched"),
    ]
    for role, family, desc, color_note in fonts:
        story.append(Paragraph(role, RULE_HEAD))
        story.append(Paragraph(f"<b>Font:</b> {family}  |  <b>Color:</b> {color_note}", BODY))
        story.append(Paragraph(desc, BODY))
        story.append(Spacer(1, 2*mm))

    # ---- 7. VFX Direction ----
    story.append(PageBreak())
    story.append(Paragraph("7. VFX DIRECTION (NIAGARA)", H1))
    story.append(HRFlowable(width="100%", thickness=0.5, color=colors.HexColor("#333355")))
    story.append(Spacer(1, 3*mm))

    vfx = [
        ("Rain System", "Persistent outdoor rain. 3 layers: heavy (near camera), medium, distant sprite sheet. "
          "Splatter on surfaces via decal spawn. All controlled by global Weather parameter."),
        ("Witch Shimmer", "Per-character Niagara emitter attached to skeleton. Emits 800 particles/s in "
          "#C77DFF → transparent. Triggers on player proximity < 8m. Magnitude scales with clue progress."),
        ("Witch Reveal Crack", "0.3s burst: 40 crack-light beams from eye sockets (#39FF14), "
          "black smoke from hands (600 particles), radial shockwave decal on ground."),
        ("Clue Sparkle", "Floating amber (#F5A623) light particles around undiscovered clue objects. "
          "Visible only within 5m. Intensity scales with player stillness time."),
        ("Crowd Dust", "Ambient dust/fog in high-density zones. Volume fog with Lumen-reactive scattering. "
          "Color: city-specific (orange/amber near food stalls, cool/blue near water)."),
        ("Player Sprint Blur", "Radial motion blur + light-trail dash effect (not physically based — "
          "expressive exaggeration). Color: neutral white. Duration: 0.4s after sprint onset."),
    ]
    for name, desc in vfx:
        story.append(Paragraph(name, RULE_HEAD))
        story.append(Paragraph(desc, BODY))
        story.append(Spacer(1, 2*mm))

    doc.build(story)
    print(f"  Saved: {out_path.name}")

# ============================================================
# SOURCE SPREADSHEET (CSV)
# ============================================================

def generate_csv(downloaded_by_board: dict, out_path: Path):
    rows = [["Board", "Image File", "Description", "Source URL", "License", "Attribution Required", "Commercial OK"]]
    license_map = {
        "Unsplash License": ("No", "Yes"),
        "Unsplash+ License": ("No", "Yes"),
        "Pexels License": ("No", "Yes"),
        "Pexels License / CC0": ("No", "Yes"),
        "CC0": ("No", "Yes"),
    }
    for key, imgs in downloaded_by_board.items():
        board_title = BOARDS[key]["title"]
        for (path, url, desc, lic) in imgs:
            attr, comm = license_map.get(lic, ("Check", "Check"))
            rows.append([board_title, path.name, desc, url, lic, attr, comm])
    with open(out_path, "w", newline="", encoding="utf-8") as f:
        writer = csv.writer(f)
        writer.writerows(rows)
    print(f"  Saved: {out_path.name}")

# ============================================================
# MAIN
# ============================================================

if __name__ == "__main__":
    print("=" * 60)
    print("  Find Her — Mood Board Generator")
    print("=" * 60)

    # 1. Download
    downloaded_by_board = download_all()

    # 2. Mood board PDFs
    print("\n=== Generating mood board PDFs ===")
    for key, board in BOARDS.items():
        imgs = downloaded_by_board.get(key, [])
        if not imgs:
            print(f"  [SKIP] Board {key} — no images downloaded")
            continue
        out_pdf = OUT / f"MoodBoard_{key}_{board['title'].split('—')[0].strip().replace(' ','_')}.pdf"
        generate_moodboard_pdf(key, board, imgs, out_pdf)

    # 3. Art Bible
    print("\n=== Generating Art Bible PDF ===")
    generate_art_bible(OUT / "Art_Bible_FindHer.pdf")

    # 4. CSV
    print("\n=== Generating source spreadsheet ===")
    generate_csv(downloaded_by_board, OUT / "Reference_Sources.csv")

    # Summary
    total = sum(len(v) for v in downloaded_by_board.values())
    print(f"\n{'=' * 60}")
    print(f"  COMPLETE — {total} images downloaded")
    print(f"  Output: {OUT}")
    print(f"{'=' * 60}")
