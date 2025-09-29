import React, { useCallback, useRef, useState } from 'react';
import {
  StyleSheet,
  View,
  Text,
  TouchableOpacity,
  Platform,
} from 'react-native';
import {
  Camera,
  useCameraDevice,
  useCameraFormat,
  useFrameProcessor,
} from 'react-native-vision-camera';
import { useIsFocused } from '@react-navigation/native';
import { runOnJS } from 'react-native-reanimated';
import Tts from 'react-native-tts';
import { Canvas, RoundedRect, Text as SkiaText, useFont } from '@shopify/react-native-skia';
import { useSafeAreaInsets } from 'react-native-safe-area-context';

import { processColorROI, simulateCVD, daltonize, ColorResult } from '../vision/frameProcessor';
import { useSettings } from '../state/settings';
import { useCVDProfile } from '../state/cvdProfile';
import Reticle from '../components/Overlay/Reticle';
import LabelTag from '../components/Overlay/LabelTag';

type Mode = 'name' | 'simulate' | 'enhance';

const CameraScreen: React.FC = () => {
  const isFocused = useIsFocused();
  const insets = useSafeAreaInsets();
  const device = useCameraDevice('back');
  const [mode, setMode] = useState<Mode>('name');
  const [colorResult, setColorResult] = useState<ColorResult | null>(null);
  const lastTTSRef = useRef<string>('');
  const { settings } = useSettings();
  const { cvdProfile } = useCVDProfile();

  // Format for 720p/30fps as per requirements
  const format = useCameraFormat(device, [
    { videoResolution: { width: 1280, height: 720 } },
    { fps: 30 },
  ]);

  // Update color result from worklet
  const updateColorResult = useCallback((result: ColorResult) => {
    setColorResult(result);
    
    // TTS announcement if enabled
    if (settings.ttsEnabled && result.name !== lastTTSRef.current) {
      lastTTSRef.current = result.name;
      Tts.speak(result.name);
    }
  }, [settings.ttsEnabled]);

  // Frame processor
  const frameProcessor = useFrameProcessor((frame) => {
    'worklet';
    
    // Calculate ROI under reticle (center of frame)
    const roiSize = 64; // pixels
    const roiX = Math.floor((frame.width - roiSize) / 2);
    const roiY = Math.floor((frame.height - roiSize) / 2);
    
    // Apply mode-specific processing
    if (mode === 'simulate') {
      simulateCVD(frame, cvdProfile);
    } else if (mode === 'enhance') {
      daltonize(frame, cvdProfile, settings.daltonizationStrength);
    }
    
    // Always process color naming for the ROI
    const result = processColorROI(frame, roiX, roiY, roiSize, roiSize);
    runOnJS(updateColorResult)(result);
  }, [mode, cvdProfile, settings.daltonizationStrength, updateColorResult]);

  if (!device) {
    return (
      <View style={styles.container}>
        <Text style={styles.errorText}>No camera device found</Text>
      </View>
    );
  }

  return (
    <View style={styles.container}>
      {isFocused && (
        <Camera
          style={StyleSheet.absoluteFill}
          device={device}
          format={format}
          isActive={true}
          frameProcessor={frameProcessor}
          fps={30}
        />
      )}
      
      {/* Overlay with reticle and label */}
      <View style={StyleSheet.absoluteFill} pointerEvents="none">
        <Reticle />
        {colorResult && (
          <LabelTag
            name={colorResult.name}
            deltaE={colorResult.deltaE}
            confidence={colorResult.confidence}
            showDeltaE={settings.showDeltaE}
          />
        )}
      </View>
      
      {/* Bottom controls */}
      <View style={[styles.bottomBar, { paddingBottom: insets.bottom }]}>
        <View style={styles.modeToggle}>
          <TouchableOpacity
            style={[styles.modeButton, mode === 'name' && styles.modeButtonActive]}
            onPress={() => setMode('name')}
          >
            <Text style={styles.modeButtonText}>Name</Text>
          </TouchableOpacity>
          <TouchableOpacity
            style={[styles.modeButton, mode === 'simulate' && styles.modeButtonActive]}
            onPress={() => setMode('simulate')}
          >
            <Text style={styles.modeButtonText}>Simulate</Text>
          </TouchableOpacity>
          <TouchableOpacity
            style={[styles.modeButton, mode === 'enhance' && styles.modeButtonActive]}
            onPress={() => setMode('enhance')}
          >
            <Text style={styles.modeButtonText}>Enhance</Text>
          </TouchableOpacity>
        </View>
      </View>
    </View>
  );
};

const styles = StyleSheet.create({
  container: {
    flex: 1,
    backgroundColor: 'black',
  },
  errorText: {
    color: 'white',
    fontSize: 16,
    textAlign: 'center',
    marginTop: 50,
  },
  bottomBar: {
    position: 'absolute',
    bottom: 0,
    left: 0,
    right: 0,
    padding: 20,
    backgroundColor: 'rgba(0, 0, 0, 0.7)',
  },
  modeToggle: {
    flexDirection: 'row',
    justifyContent: 'center',
    gap: 10,
  },
  modeButton: {
    paddingHorizontal: 20,
    paddingVertical: 10,
    borderRadius: 20,
    backgroundColor: 'rgba(255, 255, 255, 0.2)',
  },
  modeButtonActive: {
    backgroundColor: '#007AFF',
  },
  modeButtonText: {
    color: 'white',
    fontSize: 14,
    fontWeight: '600',
  },
});

export default CameraScreen;
