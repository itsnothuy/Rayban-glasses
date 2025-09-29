import { useState, useEffect, useCallback } from 'react';
import AsyncStorage from '@react-native-async-storage/async-storage';

export interface CVDProfile {
  type: 'none' | 'protanopia' | 'deuteranopia' | 'tritanopia' | 
        'protanomaly' | 'deuteranomaly' | 'tritanomaly';
  severity: number; // 0-1, where 1 is complete dichromacy
  calibratedAt?: Date;
}

const defaultProfile: CVDProfile = {
  type: 'none',
  severity: 0,
};

const STORAGE_KEY = '@ColorAssist:cvdProfile';

export const useCVDProfile = () => {
  const [cvdProfile, setCVDProfile] = useState<CVDProfile>(defaultProfile);
  const [isLoading, setIsLoading] = useState(true);

  // Load profile from storage
  useEffect(() => {
    const loadProfile = async () => {
      try {
        const stored = await AsyncStorage.getItem(STORAGE_KEY);
        if (stored) {
          const parsed = JSON.parse(stored);
          setCVDProfile({
            ...defaultProfile,
            ...parsed,
            calibratedAt: parsed.calibratedAt ? new Date(parsed.calibratedAt) : undefined,
          });
        }
      } catch (error) {
        console.error('Failed to load CVD profile:', error);
      } finally {
        setIsLoading(false);
      }
    };
    
    loadProfile();
  }, []);

  // Update profile
  const updateProfile = useCallback(async (profile: CVDProfile) => {
    setCVDProfile(profile);
    
    try {
      await AsyncStorage.setItem(STORAGE_KEY, JSON.stringify({
        ...profile,
        calibratedAt: profile.calibratedAt?.toISOString(),
      }));
    } catch (error) {
      console.error('Failed to save CVD profile:', error);
    }
  }, []);

  // Clear profile
  const clearProfile = useCallback(async () => {
    setCVDProfile(defaultProfile);
    try {
      await AsyncStorage.removeItem(STORAGE_KEY);
    } catch (error) {
      console.error('Failed to clear CVD profile:', error);
    }
  }, []);

  // Check if calibration is needed (more than 6 months old or never done)
  const needsCalibration = useCallback(() => {
    if (!cvdProfile.calibratedAt) return true;
    
    const sixMonthsAgo = new Date();
    sixMonthsAgo.setMonth(sixMonthsAgo.getMonth() - 6);
    
    return cvdProfile.calibratedAt < sixMonthsAgo;
  }, [cvdProfile]);

  return {
    cvdProfile,
    updateProfile,
    clearProfile,
    needsCalibration,
    isLoading,
  };
};
