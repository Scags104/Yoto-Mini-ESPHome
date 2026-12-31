#!/usr/bin/env bash
# Usage: ./release.sh 1.2.0
# Pins yoto-mini.yaml to the tag, bumps the ref in yoto.yaml, commits, tags, moves the stable
# branch to the tag, then puts main back to development.
# Push afterwards with: git push origin main vX.Y.Z stable
set -euo pipefail
cd "$(dirname "$0")"

v="${1:?Usage: ./release.sh 1.2.0}"
v="${v#v}"
tag="v$v"

[[ $v =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]] || { echo "Version must look like 1.2.0" >&2; exit 1; }
[[ "$(git rev-parse --abbrev-ref HEAD)" == main ]] || { echo "Run this on main" >&2; exit 1; }
git diff --quiet && git diff --cached --quiet || { echo "Commit or stash your changes first" >&2; exit 1; }
if git rev-parse -q --verify "refs/tags/$tag" >/dev/null; then echo "$tag already exists" >&2; exit 1; fi
grep -q "^## $tag\$" CHANGELOG.md || { echo "Add a '## $tag' section to CHANGELOG.md first" >&2; exit 1; }

pin() {
  sed -i -E \
    -e "s#^(  yoto_version: ).*#\1\"$2\"#" \
    -e "s#^(  yoto_components: github://Scags104/Yoto-Mini-ESPHome@).*#\1$1#" \
    -e "s#^(  yoto_assets: https://raw.githubusercontent.com/Scags104/Yoto-Mini-ESPHome/).*#\1$1#" \
    yoto-mini.yaml
}

pin "$tag" "$v"
sed -i -E "s#^(    ref: ).*#\1$tag#" yoto.yaml
grep -q "@$tag\$" yoto-mini.yaml && grep -q "ref: $tag\$" yoto.yaml || { echo "Pinning failed" >&2; exit 1; }
git commit -q -am "Release $tag"
git tag -a "$tag" -m "$tag"
git branch -f stable "$tag"

pin main dev
git commit -q -am "Back to development after $tag"

echo "Tagged $tag and moved stable to it. Push with:"
echo "  git push origin main $tag stable"
