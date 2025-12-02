# Development Guide

## Using Local vs Remote Binaries

This package supports two modes for binary dependencies:

### Remote Binaries (Default)
Downloads prebuilt XCFrameworks from remote repository.

### Local Binaries
Uses XCFrameworks from the local `XCFrameworks/` directory (for development).

## Quick Start

### For Xcode Developers

Use the helper script to switch modes:

```bash
# Enable local binaries
./use-local-binaries.sh true

# Disable local binaries (use remote)
./use-local-binaries.sh false

# Check current mode
./use-local-binaries.sh status
```

After running the script, in Xcode:
1. **File > Packages > Reset Package Caches**
2. **Product > Clean Build Folder** (⇧⌘K)
3. Build your project

## How It Works

The package checks for marker files in this order:

1. `~/.iink-use-local-binaries` (in HOME directory)
2. `.iink-use-local-binaries` in package directory (local development only)
3. No marker file found: uses remote binaries

### For Xcode Users (Recommended)

**To use local binaries:**
```bash
touch ~/.iink-use-local-binaries
```

Then in Xcode:
1. **File > Packages > Reset Package Caches**
2. **Product > Clean Build Folder** (⇧⌘K)
3. Build your project


**To switch back to remote binaries:**
```bash
rm ~/.iink-use-local-binaries
```

Then in Xcode:
1. **File > Packages > Reset Package Caches**
2. **Product > Clean Build Folder** (⇧⌘K)
3. Build your project

### For Local Package Development

When developing the package itself locally:

```bash
# Create marker in package directory
touch .iink-use-local-binaries
```

Then in Xcode:
1. **File > Packages > Reset Package Caches**
2. **Product > Clean Build Folder** (⇧⌘K)
3. Build your project

## Notes
- **For Xcode users**: Use `~/.iink-use-local-binaries` (persists, works with remote package repository)
- For local package development, `.iink-use-local-binaries` is gitignored
- The helper script manages the `~/.iink-use-local-binaries` file for you
