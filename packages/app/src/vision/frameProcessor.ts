import { VisionCameraProxy, Frame, FrameProcessorPlugin } from 'react-native-vision-camera';

// Define the native module interface
interface ColorAssistPlugin extends FrameProcessorPlugin {
  processROI(frame: Frame, x: number, y: number, width: number, height: number): {
    name: string;
    deltaE: number;
    confidence: number;
    labL: number;
    labA: number;
    labB: number;
  };
  
  simulateFrame(frame: Frame, cvdType: string, severity: number): void;
  
  daltonizeFrame(frame: Frame, cvdType: string, severity: number, strength: number): void;
}

// Get the native plugin
const plugin = VisionCameraProxy.getFrameProcessorPlugin('ColorAssist') as ColorAssistPlugin | undefined;

if (!plugin) {
  throw new Error('ColorAssist plugin not found! Please check native module installation.');
}

export interface ColorResult {
  name: string;
  deltaE: number;
  confidence: number;
  lab: {
    L: number;
    a: number;
    b: number;
  };
}

export interface CVDProfile {
  type: 'none' | 'protanopia' | 'deuteranopia' | 'tritanopia' | 
        'protanomaly' | 'deuteranomaly' | 'tritanomaly';
  severity: number; // 0-1
}

/**
 * Process a region of interest to get color information
 */
export function processColorROI(
  frame: Frame, 
  roiX: number, 
  roiY: number, 
  roiWidth: number, 
  roiHeight: number
): ColorResult {
  'worklet';
  
  const result = plugin.processROI(frame, roiX, roiY, roiWidth, roiHeight);
  
  return {
    name: result.name,
    deltaE: result.deltaE,
    confidence: result.confidence,
    lab: {
      L: result.labL,
      a: result.labA,
      b: result.labB,
    },
  };
}

/**
 * Apply CVD simulation to entire frame
 */
export function simulateCVD(frame: Frame, profile: CVDProfile): void {
  'worklet';
  
  if (profile.type === 'none') return;
  
  plugin.simulateFrame(frame, profile.type, profile.severity);
}

/**
 * Apply daltonization to enhance color separation
 */
export function daltonize(
  frame: Frame, 
  profile: CVDProfile, 
  strength: number = 1.0
): void {
  'worklet';
  
  if (profile.type === 'none') return;
  
  plugin.daltonizeFrame(frame, profile.type, profile.severity, strength);
}
