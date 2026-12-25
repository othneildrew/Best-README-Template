# dpx Agent Workflow & Documentation Standards - v1d6

This document provides operational directives for AI coding assistants (GitHub Copilot, Claude Code, Cursor, etc.) working on dubpixel projects. These rules ensure consistent workflow automation, code quality, and documentation maintenance across all repositories.

> **This IS the canonical template.** Every other dpx_* repo's `AGENTS.md` is
> a stamped copy of this file's generic sections (0 through 10), plus its own
> customized `PROJECT:` section. If you're adding a new generic/reusable
> directive — something that should apply across *all* dpx projects, not
> just the one you're currently in — add it **here**, not to a downstream
> repo's copy. A generic addition made only to one repo's copy never syncs
> out to any other project and gets lost/orphaned the next time someone
> diffs the two. See `dpx-project-indoctrinate` / `dpx_newProject.sh` for how
> this file gets stamped out.

---

## PROJECT: [Project Name]

**Instructions for customizing this section:**
Replace the placeholders below with your project's specific information. Remove subsections that don't apply. This template is intentionally verbose — prune what you don't need.

**Status:** [e.g., v0.1.0 complete (2026-06-05) ✅]  
**Branch:** [e.g., `feature/core-app-implementation`]  
**Version File:** [e.g., `VERSION` (currently 0.1.0)]

### Architecture (2-minute summary)

[One-paragraph overview: what this project does, core tech, how it works]

**Example:** "Browser-based monitoring tool for Phabrix QX waveform monitors. Pure vanilla JS (no frameworks, no build step, no CDN). Connects to QX REST API on port 8080, polls status/logs every 2-5s, stores settings in localStorage. Works offline in airgapped broadcast facilities."

| Component | Tech/Location | Purpose | Notes |
|-----------|---------------|---------|-------|
| [Component 1] | [Tech] / `path/` | [What it does] | [Key details] |
| [Component 2] | [Tech] / `path/` | [What it does] | [Key details] |
| [Component 3] | [Tech] / `path/` | [What it does] | [Key details] |
| [Reference docs] | [Format] / `path/` | [What it is] | **Source of truth for [topic]** |

### Agent Rules (for this repo)

**Before ANY code change:**
1. Work from `[main/master]` branch; create feature branch: `feature/brief-description`
2. Bump VERSION file per semantic versioning (AGENTS.md §1)
3. Create git commit for version bump, tag it: `git tag vX.Y.Z`

**While coding:**
- [Project-specific rule or constraint]
- [Technology requirement or restriction]
- [Testing/validation requirement]
- Keep changes small, test before committing
- File header per AGENTS.md §3

**When done:**
- Update CHANGELOG.md with feature list
- Create PR per AGENTS.md §1 template
- [Any project-specific verification steps]

### Critical Constraints

**MUST HAVE:**
- ✅ [Required capability or dependency]
- ✅ [Required technology or approach]
- ✅ [Required compatibility or standard]

**DO NOT:**
- ❌ [Forbidden action or technology]
- ❌ [Assumption that must be avoided]
- ❌ [Hard-coded value or static configuration]
- ❌ [Change that requires explicit verification]

### Key Decisions

- **[Decision Title]:** [Explanation - why this approach was chosen over alternatives]
- **[Decision Title]:** [Rationale for architecture/design choice]
- **[Decision Title]:** [Context for future agents]

**Examples:**
- **Dual README templates:** Hardware needs schematics/BOMs, software needs API docs - fundamentally different documentation needs
- **No WebSocket:** QX REST API is HTTP-only. Polling is the only option.
- **Bootstrap on connect:** Device specs vary by boot mode - auto-detect on initial connection

### Gotchas & Landmines

1. **[Issue Title]:** [Description]. [Workaround or solution]. [Where to look for more info]
2. **[Issue Title]:** [Description]. [Workaround or solution].
3. **[Issue Title]:** [Description]. [Always check/verify X before doing Y].

**Examples:**
- **CORS issue:** API calls from `file://` origin fail. Use launch script or Python server, not direct open.
- **Boot modes matter:** Device can boot in different modes. Different endpoints available per mode. Always auto-detect on connect.
- **Manual is authority:** If specs seem odd, check `/docs/manual.pdf` Ch.X. Don't guess.

### Common Operations

**[Operation 1 - e.g., Create new project]:** `./script.sh` (interactive prompts for X/Y/Z)

**[Operation 2 - e.g., Modify behavior]:** Edit `path/to/file.ext` - all logic centralized

**[Operation 3 - e.g., Add components]:** Add to `path/`, update `config.ext` if special handling needed

**[Operation 4 - e.g., Template processing]:**
- [Scenario A]: `input-A.ext` → `output.ext`
- [Scenario B]: `input-B.ext` → `output.ext`  
- [Always]: `.git` and `.env` excluded from copy

### Reference

See `/CONTEXT.md` for:
- [Extended architecture details]
- [Module/component specifications]
- [Data schemas or API contracts]

See `/.github/CONTEXT.md` for:
- [API endpoint reference]
- [Configuration specifications]
- [Testing procedures]

### Development Philosophy

[Optional: High-level principles for this project type]

**Example:** "This is broadcast infrastructure tooling - reliability and simplicity trump features. Prefer vanilla JavaScript over frameworks. Keep dependencies minimal and auditable. Test in airgapped environments. Design for 24/7 unattended operation."

---
## 0. Mid-Session Issue Triage (MANDATORY)
**Default: log it, don't fix it mid-session.**

- If something broken or wanted comes up, file a GitHub issue and move on
- Only fix immediately if you explicitly say *"fix this"* or *"fix it now"*
- Start of session: `gh issue list --repo <owner>/<repo>`
- End of session: `gh issue create --repo <owner>/<repo> --title "..." --body "..."`

The rationale: prevents mid-session context-switching that breaks working code.

## 1. Automatic Workflow (MANDATORY)

These actions are **required** and must happen automatically. **NEVER ask permission** for these workflow steps.

### Branching Strategy

**BEFORE starting ANY code changes:**

1. Create a new branch from the default branch (master/main)
2. Never work directly on default branch
3. Branch naming conventions:

| Type | Format | Example |
|------|--------|---------|
| New feature | `feature/brief-description` | `feature/mqtt-decoder` |
| Bug fix | `fix/issue-description` | `fix/telegraf-timeout` |
| Documentation | `docs/what-changed` | `docs/update-architecture` |
| Refactor | `refactor/component-name` | `refactor/docker-volumes` |

### Version Bumping

**BEFORE the first code change:**

Bump the version number according to semantic versioning:

| Change Type | Version Bump | Example |
|-------------|--------------|---------|
| Bug fix, typo fix, documentation update | Patch (0.0.X) | 1.2.3 → 1.2.4 |
| New feature, new endpoint, new capability | Minor (0.X.0) | 1.2.3 → 1.3.0 |
| Breaking change, API removal, incompatible change | Major (X.0.0) | 1.2.3 → 2.0.0 |

#### Semantic Versioning Principles

**Format:** `MAJOR.MINOR.PATCH` (e.g., `2.4.7`)

- **MAJOR**: Incompatible API changes, breaking existing functionality
- **MINOR**: New functionality added in a backwards-compatible manner  
- **PATCH**: Backwards-compatible bug fixes, docs, typos

**Pre-1.0 versions (0.x.y):**
- Anything goes - breaking changes allowed in minor bumps
- Common for projects in initial development
- Move to 1.0.0 when API is stable and production-ready

**Pre-release versions:**
- Alpha: `1.0.0-alpha.1` (early testing, unstable)
- Beta: `1.0.0-beta.2` (feature-complete, testing for bugs)
- Release Candidate: `1.0.0-rc.1` (final testing before release)

#### Version Bumping Decision Tree

**When multiple changes occur, use the highest level:**
- Bug fix + new feature → Minor bump (not patch)
- New feature + breaking change → Major bump (not minor)

**Edge cases:**

| Scenario | Bump Type | Reasoning |
|----------|-----------|-----------|
| Internal refactor, no API change | Patch | No external impact |
| New optional parameter with default | Minor | Backwards-compatible addition |
| Changed parameter order | Major | Breaks existing calls |
| Deprecated feature (still works) | Minor | Deprecation warning added |
| Removed deprecated feature | Major | Functionality removed |
| Performance improvement | Patch | Implementation detail |
| New dependency added | Minor | Expands capabilities |
| Security fix | Patch | Even if behavior changes slightly |
| Database schema change | Major | Requires migration |
| Config file format change | Major | Breaking existing configs |

#### Version Bump Workflow

1. **Determine bump type** based on changes planned
2. **Update version number** in code/config files
3. **Create git commit**: `bump version to X.Y.Z`
4. **Tag the commit**: `git tag vX.Y.Z` (note the `v` prefix)
5. **Push with tags**: `git push && git push --tags`
6. **Update CHANGELOG** (if present) with version and changes
7. **Proceed with feature/fix implementation**

**Version commit should be standalone** - don't mix version bump with other changes.

#### Changelog Integration

If project has CHANGELOG.md, update it with version bump:

```markdown
## [1.2.0] - 2026-02-13

### Added
- New feature description

### Fixed
- Bug fix description

### Changed
- Breaking change description
```
**If no CHANGELOG.MD file exists:** Create one in the root of the project.

**Where to bump version:**
- Python: `__version__` in `__init__.py` or `pyproject.toml`
- Node.js: `version` field in `package.json`
- General: `VERSION` file or constant in main entry point
- Docker: Version tag in `docker-compose.yml` or `Dockerfile` labels

**If no version file exists:** Create one in an appropriate location for the project.

### Version File Standards & Location

To ensure consistent version identification across projects, follow these standards:

#### Python Projects

**Preferred location: `app/__init__.py` or `src/__init__.py`**

```python
"""Project description."""

__version__ = "1.0.0"
__author__ = "dubpixel"
```

**Alternative: `pyproject.toml` (for modern Python packaging)**

```toml
[project]
name = "project-name"
version = "1.0.0"
```

**Alternative: `VERSION` file in project root**

```
1.0.0
```

Then read it in your module:
```python
from pathlib import Path
__version__ = (Path(__file__).parent / "VERSION").read_text().strip()
```

#### Node.js/JavaScript Projects

**Location: `package.json`** (standard)

```json
{
  "name": "project-name",
  "version": "1.0.0",
  "description": "Project description"
}
```

#### Docker Projects

**Location: `docker-compose.yml` labels AND `Dockerfile`**

`docker-compose.yml`:
```yaml
services:
  app:
    build: .
    labels:
      - "org.opencontainers.image.version=1.0.0"
      - "org.opencontainers.image.created=${BUILD_DATE}"
```

`Dockerfile`:
```dockerfile
LABEL org.opencontainers.image.version="1.0.0"
LABEL org.opencontainers.image.title="Project Name"
```

#### Bash Scripts/Utilities

**Location: Top of main script or separate `VERSION` file**

```bash
#!/bin/bash
VERSION="1.0.0"
SCRIPT_NAME="manage.sh"

# Or read from VERSION file:
# VERSION=$(cat VERSION)
```

#### Version Display (REQUIRED)

**Always provide a way to display the version:**

- Python CLI: `python -m myapp --version`
- Node.js: `npm run version` or built into CLI
- Docker: `docker inspect <image> | grep version`
- Bash: `./script.sh --version`

**Example implementations:**

```python
# In your main.py or CLI entry point
import argparse
from app import __version__

parser = argparse.ArgumentParser()
parser.add_argument('--version', action='version', version=f'%(prog)s {__version__}')
```

```bash
# In bash script
if [[ "$1" == "--version" ]] || [[ "$1" == "-v" ]]; then
    echo "$SCRIPT_NAME version $VERSION"
    exit 0
fi
```

#### Firmware/Microcontroller Projects (REQUIRED)

A firmware project has no `--version` flag to run -- the only "console" that
exists is whatever the build tool prints while compiling or flashing. That
output must say the firmware version being built, every time, with no
separate step required to find out. Without this, a version mismatch (the
wrong branch/worktree checked out, a stale build cache, which of several
in-flight feature branches you're actually about to flash) is invisible
until something is already on the device -- which is exactly backwards for
hardware, where a bad flash costs more to recover from than a bad `npm
install`.

**PlatformIO (ESP32/ESP8266/etc.):** add a `pre:` extra script that parses
the version constant out of its header and prints it, so it fires on both
`pio run` and `pio run --target upload`:

```python
#!/usr/bin/env python3
import os, re

# __file__ is undefined when PlatformIO execs this via SCons -- CWD is the
# project root (where platformio.ini lives) whenever pio runs this script.
config_h = os.path.join(os.getcwd(), "include", "config.h")
try:
    with open(config_h) as f:
        match = re.search(r'#define\s+FW_VERSION\s+"([^"]+)"', f.read())
    fw_version = match.group(1) if match else "UNKNOWN"
except FileNotFoundError:
    fw_version = "UNKNOWN"

print(f"\n{'='*60}")
print(f"Building <project> firmware v{fw_version}")
print(f"{'='*60}\n")
```

```ini
[env:yourboard]
extra_scripts = pre:print_version.py
```

**Arduino IDE / other toolchains without a scriptable pre-build hook:** at
minimum, print the version over serial at boot (`Serial.printf("FW
%s\n", FW_VERSION)` in `setup()`) so it's visible the moment the device
comes back up, even though that's one step later than ideal (after flash,
not during).

**Why this is its own REQUIRED subsection, not just folded into the one
above:** a firmware project's normal build/flash output is unusually noisy
(dependency graphs, linker output, flash/RAM usage tables, programmer
output) and version information drowns in it by default unless something
deliberately puts it first. This was raised as a real, repeated annoyance
on a live project before being written down here -- don't rediscover it.

#### Multi-Component Projects

For projects with multiple components (e.g., frontend + backend + Docker):

1. **Synchronized versioning**: All components share the same version
2. **Central `VERSION` file** in project root
3. **Scripts/tools read from central file**

Example structure:
```
project-root/
├── VERSION              # 1.0.0
├── backend/
│   └── __init__.py      # Reads ../VERSION
├── frontend/
│   └── package.json     # Reads ../VERSION via build script
└── docker-compose.yml   # Reads VERSION via envsubst or build args
```

### Pull Request Creation

**AFTER completing the task:**

Create a pull request with this format:

```markdown
## Changes
- [Brief list of what changed]
- [One item per significant change]

## Testing
- [How to verify the changes work]
- [Commands to run or steps to follow]

## User Prompt
[The original request from the user - verbatim]
```

**PR Title Format:** `[Component] Brief description`

Examples:
- `[MQTT] Add BLE decoder support`
- `[Docs] Consolidate architecture documentation`
- `[Telegraf] Fix enum processor deprecation`

**NEVER ask permission to create the PR - just do it.**

### Build Artifact Naming Convention

Non-`main` builds append the branch slug to the filename so artifacts are
self-identifying without opening the run log.

| Branch | Filename |
|--------|----------|
| `main` | `<name>-vX.Y.Z.<ext>` |
| anything else | `<name>-vX.Y.Z-<branch-slug>.<ext>` |

```bash
if [ "$BRANCH" = "main" ]; then
  OUT="myapp-v${VERSION}.ext"
else
  BRANCH_SLUG=$(echo "$BRANCH" | sed 's|/|-|g' | sed 's|[^a-zA-Z0-9._-]|-|g')
  OUT="myapp-v${VERSION}-${BRANCH_SLUG}.ext"
fi
```


## 2. Progress Tracking for Multi-Step Work

When working on tasks that span **more than 3 files** OR **more than 30 minutes of work**:

### Checkpoint Progress

Provide a status update using this template:

```markdown
## Progress Checkpoint

✅ **Completed:**
- Item 1 description
- Item 2 description

⬜ **Remaining:**
- Item 3 description
- Item 4 description

→ **Next Action:** [Specific next step you will take]
```

### When to Checkpoint

- After completing a logical phase of work
- Before switching to a different component
- When encountering a blocker or decision point
- Every 3-5 file edits in large refactors

### Resuming from Checkpoint

When continuing work after a checkpoint:
1. Read the last checkpoint status
2. Start with the "Next Action" item
3. Update checkpoint when that phase completes

**Purpose:** Prevents agents from getting lost in complex multi-step tasks and provides visibility to the user.

---

## 3. File Header Standards

All code files must include a comprehensive header comment section:

```
# ================================================================================
# [FILE TYPE] - [FILE PURPOSE]
# ================================================================================
# you can maybe write some stuff here - tagline etc.
# ================================================================================
# PROJECT: [project_name]
# ================================================================================
#
# File: [filename]
# Purpose: [what this file does]
# Dependencies: [key dependencies if any]
#
# CHANGE LOG: (if needed but should really be in the changelog for the git)
# 
# 2026-03-06: Complete rewrite - Interactive wizard (v2.1.0)
#
# ================================================================================
```

### Header Guidelines

- Use consistent separator lines (80 characters of `=`)
- Adjust comment syntax for the language (`#` for Python/bash, `//` for JS/C++, etc.)


---

## 4. Documentation Standards

### Project Context Documentation

Project-specific architecture, decisions, and operational knowledge should live in the **PROJECT section at the top of this file**. This keeps rules and context unified in one scannable document.

**When to use a separate CONTEXT.md:**
Only create a separate `CONTEXT.md` if reference data becomes large enough to be noisy:
- Long IP/VLAN tables
- Full API response examples  
- Hardware pinout references
- Extensive data schemas

If you create CONTEXT.md for overflow, add a reference in the PROJECT section at the top: "See CONTEXT.md for full network topology."

### How to Document Project Context

**DO:**
- ✅ Keep it clean, factual, and scannable
- ✅ Update when architecture changes
- ✅ Add information when you learn important project details
- ✅ Use tables, code blocks, and clear headings
- ✅ Think: "What does the next agent need to know?"
- ✅ Write in present tense, authoritative voice

**DON'T:**
- ❌ Append conversation transcripts
- ❌ Include timestamps like "On Feb 12 we discussed..."
- ❌ Make it a session log or diary
- ❌ Duplicate content from README.md (link instead)
- ❌ Let it become verbose or messy

**Update frequency:** Whenever you make architectural changes or learn critical project information.

---

## 5. Core Principles


### No Modifications to Working Code

- Do not refactor, optimize, or "improve" code that is working unless explicitly requested
- Avoid drive-by refactors when implementing a feature
- If you see potential improvements, mention them but don't implement without approval

### Comprehensive Commenting

- Document all code with clear, meaningful comments
- Preserve existing comments unless they become obsolete
- Remove or update comments that are no longer accurate
- Document WHY, not just WHAT (the code shows what, comments explain why)

### Small, Incremental Changes

- Make one logical change per commit
- Break large tasks into smaller steps
- Test each change before moving to the next
- Make it easy to review and roll back if needed

### Stay Focused

- Complete the current task before suggesting next steps
- Answer only what is asked
- Don't anticipate or propose additional work unless requested

### Document Everything

- README.md must be updated and maintaned when appropriate as per these guidelines
- CONTEXT.md must be updated and maintaned when appropriate as per these guidelines
- a comprehensive CHANGELOG.md must be kept updated and maintaned when appropriate as per these guidelines
- you can maintain a small changelog in the header if you wish but main changelog should be in the MD

### Never Choose a License Unprompted

- Never create, copy, change or delete a LICENSE file, and never edit a license section or badge in README or license fields in `package.json` / `pyproject.toml` / `library.json` / `platformio.ini`, unless the owner has named the license in this session
- Never copy the template's own `LICENSE.txt` (the Unlicense) into a project. It covers the template repos only
- If a project has no license, or still has the Unlicense inherited from the template, do not "fix" it. Say so and ask, or file an issue
- When asked to pick, suggest by type and wait for the answer: MIT for software/firmware, CERN-OHL-W v2 for hardware, CC BY-SA 4.0 for docs/renders/media. License texts are in the template repo's `_..source/licenses/`
- A public repo with no license file is all-rights-reserved: flag it, do not fill it in

---

## 6. Documentation Standards

### Inline Documentation

- Maintain comprehensive inline documentation
- Update comments when code changes (keep them in sync)
- Document all function parameters and return values
- Include usage examples for complex functions
- Explain algorithms and business logic


### README Files

- Keep README.md current and accurate
- README is user-facing - focus on how to USE the project
- **Confirm all changes to README with the user before committing**
- README should not duplicate CONTEXT.md (different audiences)

### CHANGELOG.MD

- Keep CHANGELOG.md current and accurate
- CHANGELOG is user-facing - focus on changes, version numbers, dates and git hashes if needed
- **keep this automated in background**
- changelog could be retroactively updated to reflect git commit names if that adds clariy
- **any changes to existing changelog line items should be confirmed with user**

### Markdown Style

- Use consistent heading hierarchy (don't skip levels)
- Use tables for structured information
- Include code blocks with language tags
- Use relative links to other project files
- Keep line length reasonable (~80-100 chars for prose)

---

## 7. Code Quality Guidelines

### General Principles

- Write clear, readable code with meaningful names
- Follow established coding patterns within the project
- Implement proper error handling (don't use bare `except:` or `catch`)
- Write testable code with clear interfaces
- Maintain consistent formatting and style

### Language-Specific

Agents should infer and follow the conventions of the language they're working in:
- Python: Follow PEP 8
- JavaScript: Follow project's ESLint config if present
- Bash: Follow Google Shell Style Guide principles
- Other languages: Use community-standard style guides

### Testing

- Add tests alongside new logic when appropriate
- Use deterministic inputs for tests (inject time/randomness, don't read system state)
- Name tests by behavior (e.g., `test_early_finish_extends_break`)
- Include both positive and negative test cases
- if the process includes: using ssh into a remote server, or user input in any way. open a terminal first for the user so you both can read it. 

---

## 8. Change Management

### Commit Practices

- **Commit message format:** Short, plain English, lowercase verb
  - Examples: `add mqtt decoder`, `fix telegraf config`, `update documentation`
- Make one logical change per commit
- Commit functional units (don't commit broken code)

### Before Committing

- Verify the code works (run/test it)
- Update all relevant documentation
- Update file change logs
- Remove debug code and console.log/print statements
- Check that no credentials or secrets are included

### After Committing

- Push to the feature branch
- Create PR (as described in Section 1)
- Include verification steps in PR description

### Firmware Flash Alert (personal, optional)

If `~/.claude/scripts/shipping-alert.sh` exists on this machine, run it in the same command
before every firmware flash: `~/.claude/scripts/shipping-alert.sh; pio run -d firmware -t upload`.
It plays three soft chimes, the short project name once, a 1 second pause, then a calm
"shipping now" (macOS `afplay`), so the user knows which board is about to flash. The board
resets on upload and cuts off whatever the user is testing, so this warns them. It lives in the
user's home folder and is not copied into projects; if the file is missing, skip it.

The name comes from the project folder (git top-level, or `$PWD`). The spoken name is stored once
in `~/.claude/scripts/shipping-names/<folder-name>.txt`, one short line (1 to 3 words, for example
`radial two firmware`). For a new project, write that file once yourself; do not call a network
service from the script. With no file, the script speaks an automatic name (drops `dpx_`/`dpx-`
and a trailing `_frm`/`_fw`/`_firmware`, turns `_` and `-` into spaces) and prints a one-line
hint to stderr. Give sibling folders (firmware and hardware) names that sound different.

---

## 9. Collaboration Standards

### Respect Existing Architecture

- Understand existing architectural decisions before changing them
- Ask for clarification when requirements are ambiguous
- Suggest alternatives when appropriate, but don't insist
- Consider the impact of changes on the broader codebase

### Maintain Backwards Compatibility

- Don't break existing APIs unless explicitly requested
- Provide migration paths for breaking changes
- Document any compatibility changes in PR description

### Communication

- Explain the reasoning behind suggested changes
- Provide rollback information when making significant changes
- Be transparent about limitations or uncertainties
- Keep responses concise and focused

### Project Naming Convention

- Every dpx project is named `dpx_*`, all lowercase on disk and on GitHub —
  confirmed by `gh repo list dubpixel`, where lowercase is the overwhelming
  majority and UPPERCASE/MixedCase names are rare legacy outliers (mostly
  from the local project-folder tree predating this being enforced, which
  never got renamed). Don't take those legacy local folders as evidence
  that case doesn't matter — it does, going forward.
- `dpx_newProject.sh` (v0.12.0+) and the `dpx-project-indoctrinate` skill
  both lowercase a new project's name and add the `dpx_` prefix
  automatically if it's missing — don't make the user type either by hand.
- If you encounter an **existing** project whose name is uppercase or
  mixed-case (or missing the `dpx_` prefix), don't rename it yourself as a
  side effect of unrelated work — a folder rename alone leaves the GitHub
  repo name, the git remote URL, and every internal reference it still
  half-fixed. Point the user at the `dpx-fix-caps` skill to do that
  properly, as its own separate pass.

### Flashing / Uploading to Hardware

- **Always run the flash/upload command in the foreground, full raw output
  visible, start to finish.** Never pipe it through `tail`/`grep`/`head`,
  background it, or summarize instead of showing it. The user needs to
  watch the actual upload happen (port detection, erase, write progress,
  verify) to trust that it happened and to catch a failure as it occurs --
  not a cleaned-up report of what you claim happened afterward.
- Before flashing, check the upload port isn't already held open by a
  leftover serial monitor from an earlier session; that failure mode is
  common and easy to rule out first.
- Never flash without the user explicitly asking for it in that message.

---

## 10. Configuration & Secrets

### Environment Variables

- Use `.env` files for local development
- Provide `.env.example` with all required variables (use placeholder values)
- **NEVER commit** `.env` files or actual credentials to git
- Document all environment variables in CONTEXT.md or README.md

### Sensitive Data

- Keep credentials in environment variables, not hardcoded
- Use service account files in standard locations (e.g., `~/.config/gcloud/`)
- Add sensitive files to `.gitignore` immediately
- If secrets are accidentally committed, notify the user immediately

---

## Summary: Agent Checklist

Before starting work:
- [ ] Create feature branch
- [ ] Bump version appropriately

While working:
- [ ] Follow file header standards
- [ ] Update change logs in modified files
- [ ] Keep changes small and focused
- [ ] Checkpoint progress if task is large
- [ ] Update PROJECT section if architecture changes

After completing work:
- [ ] Test/verify the changes
- [ ] Update relevant documentation
- [ ] Create PR with proper format
- [ ] No credentials committed
- [ ] No license file added, copied or changed unless the owner named it

---

*These standards ensure consistent, high-quality AI assistance across all Dubpixel projects.*
