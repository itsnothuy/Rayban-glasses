import { useState, useEffect, useCallback } from 'react';
import AsyncStorage from '@react-native-async-storage/async-storage';

export interface Settings {
  // Output
  hudEnabled: boolean;
  ttsEnabled: boolean;
  
  // Performance
  resolution: '720p' | '1080p';
  frameRate: 30 | 60;
  
  // Color naming
  paletteSize: number;
  uncertaintyThreshold: number;
  showDeltaE: boolean;
  
  // Enhancement
  daltonizationStrength: number;
  preserveLuminance: boolean;
  temporalSmoothingWindow: number;
  
  // Accessibility
  textSize: 'normal' | 'large' | 'extra-large';
  highContrastUI: boolean;
  hapticFeedback: boolean;
}

const defaultSettings: Settings = {
  hudEnabled: true,
  ttsEnabled: false,
  resolution: '720p',
  frameRate: 30,
  paletteSize: 16,
  uncertaintyThreshold: 2.0,
  showDeltaE: false,
  daltonizationStrength: 1.0,
  preserveLuminance: true,
  temporalSmoothingWindow: 0.7,
  textSize: 'normal',
  highContrastUI: false,
  hapticFeedback: true,
};

const STORAGE_KEY = '@ColorAssist:settings';

export const useSettings = () => {
  const [settings, setSettings] = useState<Settings>(defaultSettings);
  const [isLoading, setIsLoading] = useState(true);

  // Load settings from storage
  useEffect(() => {
    const loadSettings = async () => {
      try {
        const stored = await AsyncStorage.getItem(STORAGE_KEY);
        if (stored) {
          const parsed = JSON.parse(stored);
          setSettings({ ...defaultSettings, ...parsed });
        }
      } catch (error) {
        console.error('Failed to load settings:', error);
      } finally {
        setIsLoading(false);
      }
    };
    
    loadSettings();
  }, []);

  // Update a single setting
  const updateSetting = useCallback(async <K extends keyof Settings>(
    key: K,
    value: Settings[K]
  ) => {
    const newSettings = { ...settings, [key]: value };
    setSettings(newSettings);
    
    try {
      await AsyncStorage.setItem(STORAGE_KEY, JSON.stringify(newSettings));
    } catch (error) {
      console.error('Failed to save settings:', error);
    }
  }, [settings]);

  // Reset to defaults
  const resetSettings = useCallback(async () => {
    setSettings(defaultSettings);
    try {
      await AsyncStorage.removeItem(STORAGE_KEY);
    } catch (error) {
      console.error('Failed to reset settings:', error);
    }
  }, []);

  return {
    settings,
    updateSetting,
    resetSettings,
    isLoading,
  };
};
