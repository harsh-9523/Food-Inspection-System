#!/bin/bash
# ═════════════════════════════════════════════════════════════════════════════
# Quick YOLO Integration Build Test
# ═════════════════════════════════════════════════════════════════════════════

set -e  # Exit on error

PROJECT_DIR="/home/manish-vala/Downloads/Full_Project (1)/Full_Project/New_Pro/backup_code/Food-Inspection-System-main"

echo "═════════════════════════════════════════════════════════════════════════"
echo "🔨 YOLO Integration - Quick Build Test"
echo "═════════════════════════════════════════════════════════════════════════"

# Step 1: Check project directory
echo ""
echo "📁 Checking project directory..."
if [ ! -d "$PROJECT_DIR" ]; then
    echo "❌ Project directory not found: $PROJECT_DIR"
    exit 1
fi
echo "✅ Project directory found"

# Step 2: Verify YOLO files exist
echo ""
echo "📦 Verifying YOLO files..."
REQUIRED_FILES=(
    "config.h"
    "yolo_detector.h"
    "yolo_detector.cpp"
    "image_saver.h"
    "image_saver.cpp"
    "cameraworker.h"
    "cameraworker.cpp"
)

for file in "${REQUIRED_FILES[@]}"; do
    if [ -f "$PROJECT_DIR/$file" ]; then
        echo "  ✅ $file"
    else
        echo "  ❌ $file MISSING"
        exit 1
    fi
done

# Step 3: Check OpenCV installation
echo ""
echo "🎨 Checking OpenCV installation..."
if pkg-config --modversion opencv4 > /dev/null 2>&1; then
    OPENCV_VERSION=$(pkg-config --modversion opencv4)
    echo "  ✅ OpenCV $OPENCV_VERSION found"
else
    echo "  ⚠️  OpenCV4 not found in pkg-config"
    echo "     Trying alternative detection..."
    if dpkg -l | grep -i opencv > /dev/null; then
        echo "  ✅ OpenCV package found (may need path configuration)"
    else
        echo "  ❌ OpenCV not installed. Install with:"
        echo "     sudo apt-get install libopencv-dev"
        exit 1
    fi
fi

# Step 4: Check Qt installation
echo ""
echo "🎨 Checking Qt installation..."
if which qmake > /dev/null 2>&1; then
    QT_VERSION=$(qmake --version | grep "QMake version" | awk -F' ' '{print $NF}')
    echo "  ✅ qmake found ($QT_VERSION)"
else
    echo "  ❌ qmake not found. Install with:"
    echo "     sudo apt-get install qtbase5-dev"
    exit 1
fi

# Step 5: Clean and build
echo ""
echo "🔨 Building project..."
cd "$PROJECT_DIR"

# Backup existing build
if [ -f "Makefile" ]; then
    echo "  📋 Backing up existing Makefile..."
    mv Makefile Makefile.bak
fi

# Run qmake
echo "  🔧 Running qmake..."
qmake Food_Insception_AI.pro -o Makefile

# Clean
echo "  🧹 Cleaning previous build..."
make clean > /dev/null 2>&1 || true

# Build (show first few lines and last few lines)
echo "  🔨 Compiling..."
if make 2>&1 | tee build.log | head -20; then
    # Check if successful
    tail -5 build.log
    
    if grep -q "error:" build.log; then
        echo ""
        echo "❌ Build failed with errors:"
        grep "error:" build.log
        exit 1
    else
        echo ""
        echo "═════════════════════════════════════════════════════════════════════════"
        echo "✅ BUILD SUCCESSFUL!"
        echo "═════════════════════════════════════════════════════════════════════════"
        
        # Show executable info
        if [ -f "Food_Insception_AI" ]; then
            echo ""
            echo "📊 Build Output:"
            echo "  Executable: Food_Insception_AI"
            echo "  Size: $(du -h Food_Insception_AI | cut -f1)"
            echo "  Type: $(file Food_Insception_AI | cut -d: -f2)"
        fi
        
        echo ""
        echo "🚀 Next Steps:"
        echo "  1. Update config.h with correct YOLO model paths"
        echo "  2. Update Home.h and Home.cpp (see HOME_INTEGRATION_REFERENCE.md)"
        echo "  3. Run: ./Food_Insception_AI"
        exit 0
    fi
else
    echo ""
    echo "❌ Build failed!"
    echo "📋 Build log saved to: build.log"
    tail -50 build.log
    exit 1
fi
