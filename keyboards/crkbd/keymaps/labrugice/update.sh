#!/usr/bin/env bash
# Update QMK from upstream, rebase the keymap branch on it, and build the firmware.
#
# Usage: update.sh [--push] [--flash] [--no-build]
#   --push      also push the keymap branch to your fork (origin)
#   --flash     flash after building (put the half in bootloader mode when asked)
#   --no-build  skip compiling
#
# Everything lives inside main() so bash reads the whole script before running it:
# the rebase may rewrite this very file.

set -euo pipefail

BRANCH="dev"
KEYBOARD="crkbd/rev1"
KEYMAP="labrugice"
CONVERT_TO="sparkfun_pm2040"   # Pro Micro RP2040 controllers (was the deprecated promicro_rp2040)

main() {
    local push=0 flash=0 build=1
    for arg in "$@"; do
        case "$arg" in
            --push)     push=1 ;;
            --flash)    flash=1 ;;
            --no-build) build=0 ;;
            -h|--help)  sed -n '2,8p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
            *) echo "Unknown option: $arg" >&2; exit 1 ;;
        esac
    done

    # The keymap lives at <qmk>/keyboards/crkbd/keymaps/labrugice. Go up to the QMK root
    # by path rather than asking git: keyboards/crkbd/keymaps has its own nested repo.
    cd "$(dirname "$0")/../../../.."
    if [[ ! -d quantum || ! -d .git ]]; then
        echo "Can't find the QMK root (looked in $PWD)." >&2
        exit 1
    fi

    if ! git diff --quiet || ! git diff --cached --quiet; then
        echo "You have uncommitted changes. Commit or stash them first:" >&2
        git status --short --untracked-files=no >&2
        exit 1
    fi

    local before
    before=$(git describe --tags --abbrev=0 upstream/master 2>/dev/null || echo "?")

    step "Fetching latest QMK"
    git fetch upstream --tags --prune

    step "Fast-forwarding master"
    if [[ "$(git branch --show-current)" == "master" ]]; then
        git merge --ff-only upstream/master
    else
        git fetch . upstream/master:master
    fi

    step "Rebasing $BRANCH onto upstream/master"
    if ! git rebase upstream/master "$BRANCH"; then
        git rebase --abort || true
        echo "Rebase hit a conflict and was undone; $BRANCH is unchanged." >&2
        echo "Resolve it by hand with: git rebase upstream/master $BRANCH" >&2
        exit 1
    fi

    step "Updating submodules"
    qmk git-submodule

    echo
    echo "QMK: $before -> $(git describe --tags --abbrev=0 upstream/master)"

    if (( build )); then
        step "Compiling $KEYBOARD:$KEYMAP for $CONVERT_TO"
        qmk compile -kb "$KEYBOARD" -km "$KEYMAP" -e CONVERT_TO="$CONVERT_TO"
        echo "Firmware: $PWD/${KEYBOARD//\//_}_${KEYMAP}_${CONVERT_TO}.uf2"
    fi

    if (( push )); then
        step "Pushing $BRANCH to origin"
        git push --force-with-lease -u origin "$BRANCH"
    fi

    if (( flash )); then
        step "Flashing (press BOOT/double-tap RESET when asked; repeat for the other half)"
        qmk flash -kb "$KEYBOARD" -km "$KEYMAP" -e CONVERT_TO="$CONVERT_TO"
    fi
}

step() { printf '\n\033[1;34m==> %s\033[0m\n' "$*"; }

main "$@"
