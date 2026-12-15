CAT RUNNER — IMPROVED ASSET PACK (v2)
===================================

ENVIRONMENT LAYER CORRECTIONS
-----------------------------
The previous archive had incorrectly cropped background/scenery strips and an
incorrect ground image. In this version, the background is a complete
standalone landscape and the scenery/ground are taken from the full-width rows
of the source asset atlas using corrected bounds. The ground is now visibly
grass over soil, not a background fragment.

CAT RUNNER — ASSET PACK
=======================

Contents
--------
Images/Background/main_background.png
  Complete standalone sky, clouds, distant mountains and rolling hills (1920 x 1080). Keep static; do not repeat.

Images/Scenery/scenery_layer_seam_blended.png
  Complete horizontal scenery strip containing the cottage, trees, windmill, fence, flowers and landscape. Intended to scroll more slowly than the ground for parallax. The left/right edge transition is blended; test at runtime for visible repetition artifacts.

Images/Ground/ground_tile_seam_blended.png
  Correct grass-and-soil platform strip (1536 x 87 px). Intended to scroll at the main ground speed and be repeated using two runtime copies. The left/right edge transition is blended; test at runtime before shipping.

Images/Cat/
  cat_run_sheet.png, cat_jump_sheet.png, cat_slide_sheet.png:
    Four frames per action, arranged left-to-right in one row.
  cat_all_animations_sheet.png:
    Combined 3-row sheet; row 1 Run, row 2 Jump, row 3 Slide.
    Each row contains four frames, left-to-right.
  Generated cat art is a close visual interpretation of the supplied orange-
  and-white cat reference and red scarf, not a pixel-identical extraction of
  the original character. Check frame consistency before final use.

Images/Obstacles/
  wooden_crate.png — jump over.
  floor_spikes.png — jump over.
  elevated_platform_with_fence.png — one combined obstacle; jump over.
  low_overhead_barrier.png — slide underneath.
  obstacles_sheet.png — four obstacles, two columns by two rows.

Images/Coins/coin_animation_sheet.png
  Eight coin frames, arranged left-to-right, then top-to-bottom (4 columns x 2 rows).

Images/BonusFish/bonus_fish.png
  Separate collectible fish image.

Images/UI/
  jump_button.png, slide_button.png, pause_button.png,
  score_panel.png, coin_panel.png, game_over_panel.png,
  ui_elements_sheet.png.
  The score/coin panels and Game Over panel are blank/value-free where practical;
  render changing score and coin numbers with sf::Text. Some decorative labels
  and button labels are part of the artwork; replace with SFML text if you need
  localization or dynamic labels.

SPRITE-SHEET TECHNICAL DETAILS
------------------------------
Cat:
  Run: 4 frames, one row; individual sheet 548 x 111 px; cell canvas 137 x 111 px.
  Jump: 4 frames, one row; individual sheet 564 x 119 px; cell canvas 141 x 119 px.
  Slide: 4 frames, one row; individual sheet 632 x 90 px; cell canvas 158 x 90 px.
  Combined sheet uses a uniform 165 x 135 px cell canvas per frame.
  Combined sheet: 678 x 417 px; 4 columns x 3 rows.
  Individual action sheets: each is 4 columns x 1 row; see PNG dimensions.

Coins:
  8 frames; 4 columns x 2 rows; cell canvas 75 x 82 px.
  Sheet dimensions: 306 x 166 px.

Obstacles:
  4 separate PNGs plus a 2-column x 2-row sheet.
  Sheet cell canvas 350 x 190 px; sheet dimensions 712 x 392 px.

UI:
  Six elements in a 2-column x 3-row sheet.
  Sheet cell canvas 420 x 180 px; sheet dimensions 850 x 560 px.

Implementation notes
--------------------
- All visual assets are PNG with alpha where applicable.
- The sky/mountain background is static; scenery and ground are scrolling layers.
- For SFML, load textures once and reuse them. Set sprite texture rectangles
  using the frame sizes documented above or the actual individual PNG dimensions.
- The generated images are raster artwork. Inspect crop boundaries, alpha edges,
  scaling and tile seams in your target window before shipping.
- Audio: see Audio/README.txt. No audio files were generated.

ACTUAL PNG DIMENSIONS
---------------------
Images/BonusFish/bonus_fish.png — 124 x 84 px — RGBA
Images/Coins/coin_animation_sheet.png — 306 x 166 px — RGBA
Images/Scenery/scenery_layer_seam_blended.png — 738 x 120 px — RGBA
Images/UI/coin_panel.png — 241 x 85 px — RGBA
Images/UI/game_over_panel.png — 418 x 155 px — RGBA
Images/UI/home_restart_panel_buttons.png — 418 x 155 px — RGBA
Images/UI/jump_button.png — 215 x 160 px — RGBA
Images/UI/pause_button.png — 112 x 110 px — RGBA
Images/UI/score_panel.png — 274 x 79 px — RGBA
Images/UI/slide_button.png — 215 x 160 px — RGBA
Images/UI/ui_elements_sheet.png — 850 x 560 px — RGBA
Images/Obstacles/elevated_platform_with_fence.png — 340 x 171 px — RGBA
Images/Obstacles/floor_spikes.png — 290 x 71 px — RGBA
Images/Obstacles/low_overhead_barrier.png — 261 x 153 px — RGBA
Images/Obstacles/obstacles_sheet.png — 712 x 392 px — RGBA
Images/Obstacles/wooden_crate.png — 137 x 122 px — RGBA
Images/Cat/cat_all_animations_sheet.png — 678 x 417 px — RGBA
Images/Cat/cat_jump_sheet.png — 564 x 119 px — RGBA
Images/Cat/cat_run_sheet.png — 548 x 111 px — RGBA
Images/Cat/cat_slide_sheet.png — 632 x 90 px — RGBA
Images/Ground/ground_tile_seam_blended.png — 1520 x 48 px — RGBA
Images/Background/main_background.png — 772 x 114 px — RGBA
