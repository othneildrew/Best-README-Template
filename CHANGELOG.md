# Changelog

## v0.5.17 - _add never-choose-a-license rule to AGENTS.md_

### Added
- `AGENTS.md`: `Never Choose a License Unprompted` subsection (under Core Principles) and a checklist line. Agents must not create, copy, change or delete a LICENSE file (or license fields/badges) unless the owner names the license in the session; the template's own Unlicense `LICENSE.txt` is never copied into a project; a missing or inherited Unlicense is flagged, not fixed. Added after an audit found about 20 dpx repos that picked up the Unlicense from the template without anyone choosing it.

## v0.5.16 - _add an ESP32 sound player code template_

### Added
- `code_templates/esp32_sound_player/`: `beeps_template.h` (a non-blocking `{Hz, ms}` tone player for one speaker or piezo pin, copied from `dpx_cyd_spkrtestr` and generalised) and a `README.md` for agents adding sounds, jingles or songs. It records the rules learned on two projects (one owner of the pin, silence at boot, volume is duty, silent tail per tone, store pitches not audio, by-ear tuning) and points at the worked examples.

## v0.5.15 - _add Project Naming Convention section to AGENTS.md_

### Added
- `AGENTS.md`: `Project Naming Convention` subsection (under Collaboration Standards) -- states the `dpx_*` all-lowercase convention (confirmed by `gh repo list dubpixel`, where lowercase is the overwhelming majority), notes that `dpx_newProject.sh`/`dpx-project-indoctrinate` now enforce it automatically on project creation, and points at the new `dpx-fix-caps` skill for fixing an *existing* uppercase/mixed-case project rather than renaming it as a side effect of unrelated work.

## v0.5.14 - _firmware flash alert names the project_

### Added or Changed
- `AGENTS.md`: new "Firmware Flash Alert (personal, optional)" section. The alert plays three chimes, the short project name, a pause, then "shipping now". Documents where the name is stored (`~/.claude/scripts/shipping-names/<folder-name>.txt`), how to add one for a new project, and the automatic fallback name

## v0.5.13 - _sync firmware/flashing agent guidance_

### Added
- `AGENTS.md`: `Firmware/Microcontroller Projects (REQUIRED)` subsection (under Version Bumping) and `Flashing / Uploading to Hardware` subsection (under Collaboration Standards) -- both had been drafted and/or appended only to `dpx_new_project`'s or another repo's `AGENTS.md` instead of landing here in the canonical template, so neither synced out to new/indoctrinated projects. Added here as the source of truth; `dpx_new_project`'s copy had stray references to an unrelated repo and has been cleaned up to match.

## v0.5.12 - _compact one-line dubpixel footer snippet_

### Added or Changed
- `code_templates/web_footer_compact.html`: the compact dubpixel footer (github, issues, logo, tagline, version on one tiny line) as a paste-in snippet with markup, CSS and notes on inlining the logo and filling the version. First used in dpx_redisguise v0.10.3. The big footer in the `dpx-manual-builder` skill stays for landing pages.

## v0.5.11 - _self-hosted Pages theme, drop mattgraham attribution banner_

### Added or Changed
- replaced `remote_theme: pages-themes/midnight` with a local `_layouts/default.html` + `_sass/dpx-midnight.scss` + `assets/css/style.scss` -- same dark look and feel, no third-party gem dependency, no "Theme by mattgraham" banner rendered on the page
- dropped the custom OpenSans webfont files and bullet/hr/nav-bg GIF assets the original theme vendored; uses the system sans-serif stack and plain CSS instead, so the theme has zero vendored binary assets
- `_config.yml`: removed `remote_theme`, `theme`, and the `jekyll-remote-theme` plugin entry (no longer needed)
- credit to the original "midnight" theme design (Matt Graham) and the Rouge base16-dark syntax highlighting (Chris Kempson) kept as source comments in `_sass/dpx-midnight.scss` -- both are CC0/public-domain-style licensed so attribution isn't legally required, kept as a courtesy

## v0.5.10 - _claudeDeck status hook + favicon assets_

### Added or Changed
- wired up `dpx_claudeDeck` Stream Deck status badge for this project: `.claude/dpx-claudedeck-status-hook.sh` + `.claude/settings.json` (SessionStart/PreToolUse/Notification/Stop/SessionEnd hooks)
- added `images/dubbug_favicon.png` and `images/hotdog_favicon.png`

## v0.5.9 - _slim_v2 convention alignment_

### Added or Changed
- `README-dpx_TEMPLATE_slim_v2.md` now uses the `dpx_replace_projectName` find-replace convention (matching v3/hardware/software/3d templates) instead of `[BRACKET_TOKEN]` placeholders
- v2 keeps its Reflection sub-bullet placeholders (`_x_`/`_y_`/`_z_`) as the one remaining intentional difference from v3, which stays leaner with bare prompts only
- Built With badges (KiCad/Fusion360/FastLED) and the full commented badge reference library now match between v2 and v3

## v0.5.8 - _software template logo sub-versions_

### Added or Changed
- added `README-dpx_software_template_footer-logo.md` - logo moved out of top hero into a small footer block, hero swapped for a real product photo slot (field-tested in dpx_buttonode, issue #1)
- added `README-dpx_software_template_inline-logo.md` - logo moved inline into the `<h1>` to avoid GitHub sanitizer margin gap (field-tested in dpx_buttonode, issue #2)


## v0.5.4 - _Now using new versioning_

### Added or Changed
- didnt track stuff thru from other versions
- path fomratting for bom and ibom
- ebom is now ibom
- stray comments so now render correctly in jekyll
- added gemfile and other stuff cant 100% remember if required but everything seems gucci with pages


## Removed
- uhh. nothing i think?

## v0.5.1 - _Now using new versioning_

### Added or Changed
- added badge for fastled
- added irl images
- updated placeholder PNG + added irl placeholders
- images wrapped in detail dropdown tag
- also has HF logo
- fixed changelog
- also forgot to update the .ignore


## Removed
- blank_template.md or something - stray file NFG


## v2.0.0 - _First dubpixel version - big push_

### Added or Changed
- added badges for kicad and fusion 360
- added images for pcb front /rear plus bom
- added links to ibom in a location in the root , not where its deployed
	- this may need to change someday
- a lot of pagination and formatting
- a top logo
- reflection section
- updated table of contents 
- jekyl config for theme (for github pages cross deployment)
	- still working on rendering the details tag properly especially with summary. it should ignore and display images.
### Removed
- some demo text, other badges.
- twitter handle 
--------------
## v1.1.1

### Added or Changed
- Fixed back to top alignment (revert changes)


## v1.1.0

### Added or Changed
- Fixed back to top link alignment deprecated tag, use CSS style instead
- Added contrib.rocks to show top contributors


## v1.0.0

### Added or Changed
- Added this changelog :)
- Fixed typos in both templates
- Back to top links
- Added more "Built With" frameworks/libraries
- Changed table of contents to start collapsed
- Added checkboxes for major features on roadmap

### Removed

- Some packages/libraries from acknowledgements I no longer use