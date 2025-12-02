#!/bin/bash
# Helper script to switch between local and remote binaries for iink SDK

set -eu

origin=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)

MARKER_FILE="${HOME}/.iink-use-local-binaries"
MARKER_FILE2="${origin}/.iink-use-local-binaries"

case "${1:-}" in
    true)
        touch "${MARKER_FILE}"
        echo "✓ Use LOCAL binaries"
        echo ""
        echo "Next steps in Xcode:"
        echo "  1. File > Packages > Reset Package Caches"
        echo "  2. Product > Clean Build Folder (⇧⌘K)"
        echo "  3. Build your project"
        ;;
    false)
        rm -f "${MARKER_FILE}" "${MARKER_FILE2}"
        echo "✓ Use REMOTE binaries (default)"
        echo ""
        echo "Next steps in Xcode:"
        echo "  1. File > Packages > Reset Package Caches"
        echo "  2. Product > Clean Build Folder (⇧⌘K)"
        echo "  3. Build your project"
        ;;
    status)
        if [ -f "${MARKER_FILE}" ] || [ -f "${MARKER_FILE2}" ]; then
            echo "📍 Current mode: LOCAL binaries"
            echo "   Marker file: ${MARKER_FILE}"
        else
            echo "🌐 Current mode: REMOTE binaries (default)"
            echo "   No marker file found"
        fi
        ;;
    *)
        echo "Usage: $0 {true|false|status}"
        echo ""
        echo "Commands:"
        echo "  true     Enable local binaries"
        echo "  false    Enable remote binaries (default)"
        echo "  status   Check current mode"
        exit 1
        ;;
esac
