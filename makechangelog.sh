#!/bin/bash

# Generate an RPM-style ChangeLog from the git history.
# Commits are grouped by git tag; commits after the newest tag are grouped
# using the current version from ksensors6.spec.

set -euo pipefail

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
OUTPUT=${1:-"$SCRIPT_DIR/ChangeLog"}
MAX_LEN=${CHANGELOG_MAX_LEN:-72}

usage()
{
    cat <<EOF
Usage: $(basename "$0") [output-file]

Generate an RPM changelog from git log, grouped by git tag.
The default output file is $SCRIPT_DIR/ChangeLog.

Environment:
  CHANGELOG_MAX_LEN  Maximum length of each commit description (default: 72)
EOF
}

case "$OUTPUT" in
    -h|--help)
        usage
        exit 0
        ;;
esac

if ! [[ "$MAX_LEN" =~ ^[0-9]+$ ]] || (( MAX_LEN < 8 )); then
    echo "Invalid CHANGELOG_MAX_LEN: $MAX_LEN" >&2
    exit 1
fi

if ! command -v git >/dev/null 2>&1; then
    echo "git not found" >&2
    exit 1
fi

if ! git -C "$SCRIPT_DIR" rev-parse --is-inside-work-tree >/dev/null 2>&1; then
    echo "$SCRIPT_DIR is not inside a git repository" >&2
    exit 1
fi

if ! git -C "$SCRIPT_DIR" rev-parse --verify HEAD >/dev/null 2>&1; then
    echo "No git commits found" >&2
    exit 1
fi

OUT_DIR=$(dirname "$OUTPUT")
if [ ! -d "$OUT_DIR" ]; then
    echo "Output directory does not exist: $OUT_DIR" >&2
    exit 1
fi

cd "$SCRIPT_DIR"

TMP_FILE=$(mktemp "$OUT_DIR/.ChangeLog.XXXXXX")
trap 'rm -f "$TMP_FILE"' EXIT

shorten()
{
    local text="$1"
    text="${text#"${text%%[![:space:]]*}"}"
    text="${text%"${text##*[![:space:]]}"}"

    if (( ${#text} > MAX_LEN )); then
        text="${text:0:MAX_LEN-3}..."
    fi
    printf '%s' "$text"
}

get_spec_version()
{
    local spec
    for spec in ksensors6.spec ksensors5.spec; do
        if [ -f "$spec" ]; then
            sed -n 's/^%global[[:space:]][[:space:]]*file_version[[:space:]][[:space:]]*\([^[:space:]]*\).*/\1/p' "$spec" | head -n 1
            return 0
        fi
    done
    return 0
}

normalize_version()
{
    local version="$1"
    if [ -n "$version" ] && [[ "$version" != *-* ]]; then
        version="${version}-1"
    fi
    printf '%s' "$version"
}

version_from_tag()
{
    local tag="$1"
    if [[ "$tag" =~ ^v([0-9].*)$ ]]; then
        tag="${BASH_REMATCH[1]}"
    fi
    normalize_version "$tag"
}

tag_date()
{
    local tag="$1"
    if git show-ref --verify --quiet "refs/tags/$tag"; then
        LC_ALL=C git for-each-ref \
            --format='%(creatordate:format:%a %b %d %Y)' \
            "refs/tags/$tag"
    else
        LC_ALL=C git log -1 --date=format:'%a %b %d %Y' --format='%ad' "$tag"
    fi
}

write_entry()
{
    local ref="$1"
    local range="$2"
    local version="$3"
    local date author subject
    local -A seen=()

    if [ "$(git rev-list --count "$range")" -eq 0 ]; then
        return 0
    fi

    date=$(tag_date "$ref")
    author=$(git log -1 --format='%an <%ae>' "$ref")

    printf '* %s %s - %s\n' "$date" "$author" "$version" >> "$TMP_FILE"
    while IFS= read -r subject; do
        subject=$(shorten "$subject")
        if [ -n "$subject" ] && [ -z "${seen[$subject]:-}" ]; then
            seen["$subject"]=1
            printf -- '- %s\n' "$subject" >> "$TMP_FILE"
        fi
    done < <(git log --format='%s' "$range")
    printf '\n' >> "$TMP_FILE"
}

mapfile -t TAGS < <(
    git for-each-ref --merged=HEAD --format='%(refname:short)' refs/tags |
    while IFS= read -r tag; do
        key="$tag"
        if [[ "$tag" =~ ^v([0-9].*)$ ]]; then
            key="${BASH_REMATCH[1]}"
        fi
        printf '%s\t%s\n' "$key" "$tag"
    done | sort -V -k1,1 | cut -f2-
)

CURRENT_VERSION=$(normalize_version "$(get_spec_version)")

if [ "${#TAGS[@]}" -eq 0 ]; then
    write_entry HEAD HEAD "${CURRENT_VERSION:-0.0.0-1}"
else
    last_index=$((${#TAGS[@]} - 1))
    last_tag="${TAGS[$last_index]}"
    last_version=$(version_from_tag "$last_tag")
    tag_end=$last_index

    if [ "$(git rev-list --count "$last_tag..HEAD")" -gt 0 ]; then
        current_version=${CURRENT_VERSION:-$last_version}
        if [ "$current_version" = "$last_version" ]; then
            if (( last_index > 0 )); then
                previous_tag="${TAGS[$((last_index - 1))]}"
                write_entry HEAD "${previous_tag}..HEAD" "$current_version"
            else
                write_entry HEAD HEAD "$current_version"
            fi
            tag_end=$((last_index - 1))
        else
            write_entry HEAD "${last_tag}..HEAD" "$current_version"
        fi
    fi

    for ((i = tag_end; i >= 0; i--)); do
        tag="${TAGS[$i]}"
        version=$(version_from_tag "$tag")
        if (( i == 0 )); then
            range="$tag"
        else
            range="${TAGS[$((i - 1))]}..$tag"
        fi
        write_entry "$tag" "$range" "$version"
    done
fi

mv "$TMP_FILE" "$OUTPUT"
trap - EXIT
