# 🧪 TESTING GUIDE - Run New Fixed Build

## Quick Start

```bash
# Go to build directory
cd "/home/manish-vala/Downloads/Full_Project (1)/Full_Project/New_Pro/backup_code/build-Food_Insception_AI-Desktop_Qt_5_12_9_GCC_64bit-Debug/"

# Run the application
./Food_Insception_AI
```

---

## What Should Happen (FIXED BEHAVIOR)

### ✅ On Startup (Login Screen)
- Application starts cleanly
- **NO camera light turns on** (camera stays offline)
- Login screen appears
- No errors in console about threading

### ✅ After Login (Home/Camera Page)
- Camera stays OFF (no data light/noise)
- Video label shows placeholder image
- **START button is clickable**
- **STOP button is greyed out**

### ✅ After Clicking START
```
Expected Console:
CameraWorker: Camera initialized successfully
CameraWorker: YOLO detector initialized successfully
```

- Camera light turns ON
- Live video appears in camera label
- No "Cannot create children" errors
- **Detector starts working** - watch for bounding boxes when food is present

### ✅ During Detection (When Food Visible)
```
Expected Console:
Detected: Apple (Fruit) | Confidence: 0.92 | Status: Good | Total: 1
Detected: Potato (Vegetable) | Confidence: 0.87 | Status: Good | Total: 2
```

- ✅ Bounding boxes appear around detected food
- ✅ Food name displays (e.g., "Apple", not just box)
- ✅ Confidence % shows (e.g., "92%")
- ✅ Status shows ("Good" or "Bad")
- ✅ Total counter increments
- ✅ Good/Bad counters update

### ✅ After Clicking STOP
- Camera light turns OFF
- Frame freezes on last capture
- Session data saves to database
- Report shows with final counts

### ✅ On Exit
- Cleanly shuts down
- No resource leaks
- No hanging processes

---

## Critical Verification Points

### 🔴 RED FLAGS - If You See These, Something's Wrong

1. **"Cannot queue arguments of type 'AIResult'"**
   - Status: SHOULD BE FIXED ✅
   - If still present: main.cpp not recompiled

2. **"Cannot create children for parent in different thread"**
   - Status: SHOULD BE FIXED ✅
   - If still present: home.cpp not recompiled

3. **Camera auto-starts on login**
   - Status: SHOULD BE FIXED ✅
   - If happening: Old executable still running

4. **No bounding boxes or food labels**
   - Status: Check config.h paths
   - Cause: YOLO model files not found

5. **Bounding boxes but no food name**
   - Status: Check obj.names file
   - Cause: YoloDetector not returning labels

### 🟢 GREEN LIGHTS - Everything Working

- Camera starts only after START clicked
- YOLO detection active (bounding boxes appear)
- Food names display correctly
- Stable detection counts items once
- Session saves when STOP clicked

---

##  Troubleshooting

### "Binary file not found"
```bash
# Rebuild from scratch
cd /home/manish-vala/Downloads/Full_Project\ \(1\)/Full_Project/New_Pro/backup_code/build-Food_Insception_AI-Desktop_Qt_5_12_9_GCC_64bit-Debug/
make clean
make -j4
```

### "Port already in use" or "Device busy"
```bash
# Clean up old processes
killall Food_Insception_AI
# Restart fresh
./Food_Insception_AI
```

### "YOLO model not found"
- Check config.h for correct paths
- Verify files exist:
  ```bash
  ls /path/to/yolov4.cfg
  ls /path/to/yolov4.weights
  ls /path/to/obj.names
  ```

### "No YOLO detections / Blank labels"
- Verify obj.names contains your food classes
- Test with bright lighting
- Check YOLO model is trained on your food items

---

## Performance Notes

### Expected Timings
- **Startup**: 2-3 seconds
- **YOLO load**: 5-10 seconds (first time)
- **Detection**: 30-100ms per frame (depends on CPU)
- **UI update**: <15ms (smooth)

### CPU/Memory
- **Idle** (no capture): <1% CPU, 150MB RAM
- **Capturing** (no detection): 2-5% CPU
- **With YOLO**: 10-20% CPU (quad-core)

### Camera FPS
- Target: 30 FPS
- Actual with YOLO: 15-25 FPS (depends on model size)

---

## Test Sequence (Complete Workflow)

1. **Login Test**
   - Login with valid credentials
   - Verify camera stays off

2. **Startup Test**
   - Click START
   - Confirm camera initializes
   - Confirm YOLO loads

3. **Detection Test**
   - Show food to camera
   - Verify bounding box appears
   - Verify food name shows
   - Verify confidence displays

4. **Counting Test**
   - Show 3 different foods
   - Verify each counted once
   - Verify counters increment
   - Verify Good/Bad classification

5. **Save Test**
   - Click STOP
   - Verify session saves
   - Check database for records
   - Verify report shows data

6. **Cleanup Test**
   - Close application
   - Verify clean exit
   - No processes hanging
   - Check logs for errors

---

## Success Criteria ✅

When you see ALL of these:
- ✅ No threading errors in console
- ✅ Camera doesn't auto-start
- ✅ START/STOP buttons work
- ✅ YOLO detections show
- ✅ Food names display  
- ✅ Counters increment
- ✅ Session saves

**→ YOLO AI is WORKING! 🎉**

---

## Need Help?

If something goes wrong:
1. Check console output for error messages
2. Verify config.h paths are correct
3. Ensure YOLO model files exist
4. Try rebuilding: `make clean && make -j4`
5. Check that new executable is being run (not old one)

**Current Build**: `/path/to/build-Food_Insception_AI-Desktop_Qt_5_12_9_GCC_64bit-Debug/Food_Insception_AI`

---

Good luck! 🚀
