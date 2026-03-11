# 🏗️ BUILD AND TEST GUIDE

## Quick Start After Code Changes

### Step 1: Navigate to Project
```bash
cd "/home/manish-vala/Downloads/Full_Project (1)/Full_Project/New_Pro/backup_code/Food-Inspection-System-main"
```

### Step 2: Clean Build
```bash
qmake Food_Insception_AI.pro
make clean
make -j4
```

### Step 3: Verify YOLO Paths
Open `config.h` and ensure paths exist:
```cpp
const std::string CFG_PATH = "/YOUR/YOLO/yolov4.cfg";
const std::string WEIGHTS_PATH = "/YOUR/YOLO/yolov4.weights";
const std::string NAMES_PATH = "/YOUR/YOLO/obj.names";
```

Each file must exist before running!

### Step 4: Run Application
```bash
./Food_Insception_AI
```

### Step 5: Test YOLO Detection
1. Login with your credentials
2. Navigate to **Home** (Camera page)
3. Click **START**
4. Point camera at food item
5. ✅ Should see:
   - Live video feed
   - **Bounding box** when food detected
   - **Food name** (e.g., "Apple", "Potato")
   - **Confidence %** (e.g., "92%")
   - **Status** (Good/Bad)
   - **Counters** incrementing (Total: 3, Good: 2, Bad: 1)
6. Click **STOP** when done

---

## Expected Console Output

```
✅ Camera initialized successfully
✅ YOLO detector initialized successfully
Captured frame: 640x480
Detected: Apple (Fruit) | Confidence: 0.92 | Status: Good | Total: 1
Detected: Potato (Vegetable) | Confidence: 0.87 | Status: Good | Total: 2
Detected: Banana (Fruit) | Confidence: 0.85 | Status: Good | Total: 3
...
Session saved successfully
```

---

## If Build Fails

### Error: "std::make_unique not found"
**Solution:** Check .pro file has `CONFIG += c++17`

### Error: "undefined reference to YoloDetector"
**Solution:** Check .pro file has yolo_detector.cpp in SOURCES

### Error: "Cannot find OpenCV"
**Solution:** Install: `sudo apt-get install libopencv-dev`

### Error: "YOLO model not found"
**Solution:** Check config.h paths - files must exist at those paths

---

## Troubleshooting Checklist

- [ ] qmake ran without errors
- [ ] make clean succeeded
- [ ] make -j4 completed without warnings
- [ ] Executable created (./Food_Insception_AI)
- [ ] config.h paths verified
- [ ] YOLO model files exist
- [ ] obj.names contains your food classes
- [ ] Camera device available (/dev/video0)
- [ ] App starts login screen
- [ ] Login successful
- [ ] Home page loads
- [ ] START button enables camera
- [ ] Food detection shows labels
- [ ] Counters increment
- [ ] STOP button works

---

## Next Steps

1. ✅ Build: `qmake && make clean && make -j4`
2. ✅ Test: Run app and verify YOLO detection shows food names
3. ✅ Validate: Check counters increment correctly
4. ✅ Deploy: Run in production with real food inspection workflow

**Your AI detection system is ready!** 🚀
