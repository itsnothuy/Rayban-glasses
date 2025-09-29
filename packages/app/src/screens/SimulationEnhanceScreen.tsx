import React, { useState } from 'react';
import {
  StyleSheet,
  View,
  Text,
  TouchableOpacity,
  ScrollView,
} from 'react-native';
import { Camera, useCameraDevice, useFrameProcessor } from 'react-native-vision-camera';
import { useIsFocused } from '@react-navigation/native';
import Slider from '@react-native-community/slider';
import { simulateCVD, daltonize } from '../vision/frameProcessor';
import { useCVDProfile } from '../state/cvdProfile';

type TabType = 'simulate' | 'enhance';

const SimulationEnhanceScreen: React.FC = () => {
  const isFocused = useIsFocused();
  const device = useCameraDevice('back');
  const { cvdProfile, updateProfile } = useCVDProfile();
  const [activeTab, setActiveTab] = useState<TabType>('simulate');
  const [severity, setSeverity] = useState(cvdProfile.severity);
  const [enhanceStrength, setEnhanceStrength] = useState(1.0);

  const cvdTypes = [
    { value: 'protanopia', label: 'Protanopia' },
    { value: 'deuteranopia', label: 'Deuteranopia' },
    { value: 'tritanopia', label: 'Tritanopia' },
    { value: 'protanomaly', label: 'Protanomaly' },
    { value: 'deuteranomaly', label: 'Deuteranomaly' },
    { value: 'tritanomaly', label: 'Tritanomaly' },
  ] as const;

  const frameProcessor = useFrameProcessor((frame) => {
    'worklet';
    
    if (activeTab === 'simulate') {
      simulateCVD(frame, { type: cvdProfile.type, severity });
    } else {
      daltonize(frame, { type: cvdProfile.type, severity }, enhanceStrength);
    }
  }, [activeTab, cvdProfile.type, severity, enhanceStrength]);

  if (!device) {
    return (
      <View style={styles.container}>
        <Text style={styles.errorText}>No camera device found</Text>
      </View>
    );
  }

  return (
    <View style={styles.container}>
      {/* Camera Preview */}
      <View style={styles.preview}>
        {isFocused && (
          <Camera
            style={StyleSheet.absoluteFill}
            device={device}
            isActive={true}
            frameProcessor={frameProcessor}
            fps={30}
          />
        )}
      </View>

      {/* Controls */}
      <ScrollView style={styles.controls}>
        {/* Tab Selector */}
        <View style={styles.tabBar}>
          <TouchableOpacity
            style={[styles.tab, activeTab === 'simulate' && styles.tabActive]}
            onPress={() => setActiveTab('simulate')}
          >
            <Text style={[styles.tabText, activeTab === 'simulate' && styles.tabTextActive]}>
              Simulate
            </Text>
          </TouchableOpacity>
          <TouchableOpacity
            style={[styles.tab, activeTab === 'enhance' && styles.tabActive]}
            onPress={() => setActiveTab('enhance')}
          >
            <Text style={[styles.tabText, activeTab === 'enhance' && styles.tabTextActive]}>
              Enhance
            </Text>
          </TouchableOpacity>
        </View>

        {/* CVD Type Selector */}
        <View style={styles.section}>
          <Text style={styles.sectionTitle}>CVD Type</Text>
          <View style={styles.typeGrid}>
            {cvdTypes.map((type) => (
              <TouchableOpacity
                key={type.value}
                style={[
                  styles.typeButton,
                  cvdProfile.type === type.value && styles.typeButtonActive,
                ]}
                onPress={() => updateProfile({ ...cvdProfile, type: type.value })}
              >
                <Text
                  style={[
                    styles.typeButtonText,
                    cvdProfile.type === type.value && styles.typeButtonTextActive,
                  ]}
                >
                  {type.label}
                </Text>
              </TouchableOpacity>
            ))}
          </View>
        </View>

        {/* Severity Slider */}
        <View style={styles.section}>
          <View style={styles.sliderHeader}>
            <Text style={styles.sectionTitle}>Severity</Text>
            <Text style={styles.sliderValue}>{(severity * 100).toFixed(0)}%</Text>
          </View>
          <Slider
            style={styles.slider}
            minimumValue={0}
            maximumValue={1}
            value={severity}
            onValueChange={setSeverity}
            minimumTrackTintColor="#007AFF"
            maximumTrackTintColor="#d3d3d3"
          />
          <View style={styles.sliderLabels}>
            <Text style={styles.sliderLabel}>Normal</Text>
            <Text style={styles.sliderLabel}>Complete</Text>
          </View>
        </View>

        {/* Enhancement Strength (only for enhance tab) */}
        {activeTab === 'enhance' && (
          <View style={styles.section}>
            <View style={styles.sliderHeader}>
              <Text style={styles.sectionTitle}>Enhancement Strength</Text>
              <Text style={styles.sliderValue}>{(enhanceStrength * 100).toFixed(0)}%</Text>
            </View>
            <Slider
              style={styles.slider}
              minimumValue={0}
              maximumValue={1}
              value={enhanceStrength}
              onValueChange={setEnhanceStrength}
              minimumTrackTintColor="#007AFF"
              maximumTrackTintColor="#d3d3d3"
            />
          </View>
        )}

        {/* Info Box */}
        <View style={styles.infoBox}>
          <Text style={styles.infoTitle}>
            {activeTab === 'simulate' ? 'Simulation Mode' : 'Enhancement Mode'}
          </Text>
          <Text style={styles.infoText}>
            {activeTab === 'simulate'
              ? 'See how colors appear to people with color vision deficiency. Adjust severity for anomalous trichromacy.'
              : 'Apply daltonization to enhance color separation while preserving luminance. Higher strength provides more correction.'}
          </Text>
        </View>
      </ScrollView>
    </View>
  );
};

const styles = StyleSheet.create({
  container: {
    flex: 1,
    backgroundColor: 'black',
  },
  preview: {
    height: '40%',
    backgroundColor: 'black',
  },
  errorText: {
    color: 'white',
    fontSize: 16,
    textAlign: 'center',
    marginTop: 50,
  },
  controls: {
    flex: 1,
    backgroundColor: '#f5f5f5',
  },
  tabBar: {
    flexDirection: 'row',
    backgroundColor: 'white',
    borderBottomWidth: 1,
    borderBottomColor: '#e0e0e0',
  },
  tab: {
    flex: 1,
    paddingVertical: 16,
    alignItems: 'center',
    borderBottomWidth: 2,
    borderBottomColor: 'transparent',
  },
  tabActive: {
    borderBottomColor: '#007AFF',
  },
  tabText: {
    fontSize: 16,
    color: '#666',
  },
  tabTextActive: {
    color: '#007AFF',
    fontWeight: '600',
  },
  section: {
    backgroundColor: 'white',
    marginTop: 16,
    padding: 16,
  },
  sectionTitle: {
    fontSize: 16,
    fontWeight: '600',
    marginBottom: 12,
  },
  typeGrid: {
    flexDirection: 'row',
    flexWrap: 'wrap',
    gap: 8,
  },
  typeButton: {
    paddingHorizontal: 16,
    paddingVertical: 10,
    borderRadius: 8,
    backgroundColor: '#f0f0f0',
    borderWidth: 1,
    borderColor: '#e0e0e0',
  },
  typeButtonActive: {
    backgroundColor: '#007AFF',
    borderColor: '#007AFF',
  },
  typeButtonText: {
    fontSize: 14,
    color: '#333',
  },
  typeButtonTextActive: {
    color: 'white',
    fontWeight: '600',
  },
  sliderHeader: {
    flexDirection: 'row',
    justifyContent: 'space-between',
    alignItems: 'center',
    marginBottom: 8,
  },
  sliderValue: {
    fontSize: 16,
    color: '#007AFF',
    fontWeight: '600',
  },
  slider: {
    width: '100%',
    height: 40,
  },
  sliderLabels: {
    flexDirection: 'row',
    justifyContent: 'space-between',
  },
  sliderLabel: {
    fontSize: 12,
    color: '#666',
  },
  infoBox: {
    backgroundColor: '#e8f4fd',
    padding: 16,
    margin: 16,
    borderRadius: 8,
  },
  infoTitle: {
    fontSize: 16,
    fontWeight: '600',
    color: '#0066cc',
    marginBottom: 8,
  },
  infoText: {
    fontSize: 14,
    color: '#0066cc',
    lineHeight: 20,
  },
});

export default SimulationEnhanceScreen;
