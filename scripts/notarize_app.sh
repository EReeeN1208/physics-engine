#!/bin/bash

set -e  # Exit on error

cd ../cmake-build-debug

APP_NAME="physics-engine-demo.app"
ZIP_NAME="physics-engine-demo.zip"
STAPLED_ZIP="physics-engine-demo-stapled.zip"
KEYCHAIN_PROFILE="notary-profile"

echo "=== Step 1: Verify app bundle exists ==="
if [ ! -d "$APP_NAME" ]; then
    echo "Error: $APP_NAME not found"
    exit 1
fi

echo "=== Step 2: Verify code signature ==="
codesign -vvv --deep --strict "$APP_NAME"
codesign -dvvv "$APP_NAME"

echo "=== Step 3: Create zip for notarization ==="
rm -f "$ZIP_NAME"
ditto -c -k --keepParent "$APP_NAME" "$ZIP_NAME"

echo "=== Step 4: Submit for notarization ==="
xcrun notarytool submit "$ZIP_NAME" \
    --keychain-profile "$KEYCHAIN_PROFILE" \
    --wait

echo "=== Step 5: Staple notarization ticket ==="
xcrun stapler staple "$APP_NAME"

echo "=== Step 6: Validate stapling ==="
xcrun stapler validate "$APP_NAME"

echo "=== Step 7: Verify with spctl ==="
spctl --assess --verbose=4 --type install "$APP_NAME"

echo "=== Step 8: Create distribution package ==="
rm -f "$STAPLED_ZIP"
ditto -c -k --keepParent "$APP_NAME" "$STAPLED_ZIP"

echo "=== Done! ==="
echo "Distribute: $STAPLED_ZIP"
echo ""
echo "Test on other Mac:"
echo "  unzip $STAPLED_ZIP"
echo "  open $APP_NAME"