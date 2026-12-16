#!/bin/bash
# Builds Briino-106-Installer.pkg from the built plugin bundles.
# Usage: installer/macos/build-pkg.sh <artefacts dir> <version> <output.pkg>
#   <artefacts dir> is build/Briino106_artefacts/Release (holds AU/, VST3/, Standalone/)
set -euo pipefail

ART="$1"; VERSION="$2"; OUT="$3"
HERE="$(cd "$(dirname "$0")" && pwd)"
WORK="$(mktemp -d)"
trap 'rm -rf "$WORK"' EXIT

stage() { # name source-bundle
  mkdir -p "$WORK/root-$1"
  ditto "$2" "$WORK/root-$1/$(basename "$2")"
  # Never relocate onto some other copy of the bundle the user may have elsewhere.
  pkgbuild --analyze --root "$WORK/root-$1" "$WORK/$1.plist"
  plutil -replace 0.BundleIsRelocatable -bool NO "$WORK/$1.plist"
}

stage au   "$ART/AU/Briino-106.component"
stage vst3 "$ART/VST3/Briino-106.vst3"
stage app  "$ART/Standalone/Briino-106.app"

pkgbuild --root "$WORK/root-au" --component-plist "$WORK/au.plist" \
  --identifier dk.briino106.synth.au --version "$VERSION" \
  --install-location "/Library/Audio/Plug-Ins/Components" \
  --scripts "$HERE/scripts" "$WORK/briino106-au.pkg"
pkgbuild --root "$WORK/root-vst3" --component-plist "$WORK/vst3.plist" \
  --identifier dk.briino106.synth.vst3 --version "$VERSION" \
  --install-location "/Library/Audio/Plug-Ins/VST3" "$WORK/briino106-vst3.pkg"
pkgbuild --root "$WORK/root-app" --component-plist "$WORK/app.plist" \
  --identifier dk.briino106.synth.app --version "$VERSION" \
  --install-location "/Applications" "$WORK/briino106-app.pkg"

sed "s/@VERSION@/$VERSION/g" "$HERE/distribution.xml" > "$WORK/distribution.xml"
productbuild --distribution "$WORK/distribution.xml" --resources "$HERE/resources" \
  --package-path "$WORK" "$OUT"
echo "Built $OUT"
