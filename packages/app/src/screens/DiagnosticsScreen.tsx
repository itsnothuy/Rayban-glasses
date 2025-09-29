import React, { useState, useEffect, useRef } from 'react';
import {
  StyleSheet,
  View,
  Text,
  ScrollView,
  TouchableOpacity,
  Platform,
} from 'react-native';
import { Camera, useCameraDevice, useFrameProcessor } from 'react-native-vision-camera';
import { useIsFocused } from '@react-navigation/native';
import { processColorROI } from '../vision/frameProcessor';

interface LatencyMetrics {
  current: number;
  mean: number;
  p95: number;
  min: number;
  max: number;
}

interface DeviceInfo {
  platform: string;
  osVersion: string;
  device: string;
}

const DiagnosticsScreen: React.FC = () => {
  const isFocused = useIsFocused();
  const device = useCameraDevice('back');
  const [fps, setFps] = useState(0);
  const [latency, setLatency] = useState<LatencyMetrics>({
    current: 0,
    mean: 0,
    p95: 0,
    min: Infinity,
    max: 0,
  });
  const [deviceInfo] = useState<DeviceInfo>({
    platform: Platform.OS,
    osVersion: Platform.Version.toString(),
    device: Platform.select({ ios: 'iOS Device', android: 'Android Device' }) || 'Unknown',
  });

  const frameTimesRef = useRef<number[]>([]);
  const lastFrameTimeRef = useRef<number>(Date.now());
  const frameCountRef = useRef(0);

  // Calculate FPS
  useEffect(() => {
    const interval = setInterval(() => {
      setFps(frameCountRef.current);
      frameCountRef.current = 0;
    }, 1000);

    return () => clearInterval(interval);
  }, []);

  const frameProcessor = useFrameProcessor((frame) => {
    'worklet';
    
    const startTime = Date.now();
    
    // Process ROI
    const roiSize = 64;
    const roiX = Math.floor((frame.width - roiSize) / 2);
    const roiY = Math.floor((frame.height - roiSize) / 2);
    
    processColorROI(frame, roiX, roiY, roiSize, roiSize);
    
    const endTime = Date.now();
    const processingTime = endTime - startTime;
    
    // Update metrics (using runOnJS would be needed for actual state updates)
    frameCountRef.current++;
    frameTimesRef.current.push(processingTime);
    
    // Keep only last 100 frames
    if (frameTimesRef.current.length > 100) {
      frameTimesRef.current.shift();
    }
    
    // Calculate metrics
    if (frameTimesRef.current.length > 0) {
      const sorted = [...frameTimesRef.current].sort((a, b) => a - b);
      const p95Index = Math.floor(sorted.length * 0.95);
      const mean = sorted.reduce((a, b) => a + b, 0) / sorted.length;
      
      const newMetrics = {
        current: processingTime,
        mean,
        p95: sorted[p95Index],
        min: sorted[0],
        max: sorted[sorted.length - 1],
      };
      
      // Would use runOnJS here to update state
      // runOnJS(setLatency)(newMetrics);
    }
  }, []);

  const renderMetric = (label: string, value: string, status?: 'good' | 'warning' | 'error') => (
    <View style={styles.metricRow}>
      <Text style={styles.metricLabel}>{label}</Text>
      <Text style={[
        styles.metricValue,
        status === 'good' && styles.metricGood,
        status === 'warning' && styles.metricWarning,
        status === 'error' && styles.metricError,
      ]}>
        {value}
      </Text>
    </View>
  );

  const getLatencyStatus = (value: number): 'good' | 'warning' | 'error' => {
    if (value <= 100) return 'good';
    if (value <= 150) return 'warning';
    return 'error';
  };

  if (!device) {
    return (
      <View style={styles.container}>
        <Text style={styles.errorText}>No camera device found</Text>
      </View>
    );
  }

  return (
    <View style={styles.container}>
      {/* Small camera preview */}
      <View style={styles.previewContainer}>
        {isFocused && (
          <Camera
            style={StyleSheet.absoluteFill}
            device={device}
            isActive={true}
            frameProcessor={frameProcessor}
            fps={30}
          />
        )}
        <View style={styles.previewOverlay}>
          <Text style={styles.previewText}>Live Preview</Text>
        </View>
      </View>

      {/* Metrics */}
      <ScrollView style={styles.content}>
        {/* Performance Metrics */}
        <View style={styles.section}>
          <Text style={styles.sectionTitle}>Performance Metrics</Text>
          {renderMetric('FPS', `${fps}`, fps >= 25 ? 'good' : 'warning')}
          {renderMetric(
            'Current Latency',
            `${latency.current.toFixed(1)} ms`,
            getLatencyStatus(latency.current)
          )}
          {renderMetric(
            'Mean Latency',
            `${latency.mean.toFixed(1)} ms`,
            getLatencyStatus(latency.mean)
          )}
          {renderMetric(
            '95th Percentile',
            `${latency.p95.toFixed(1)} ms`,
            getLatencyStatus(latency.p95)
          )}
          {renderMetric('Min Latency', `${latency.min === Infinity ? 0 : latency.min.toFixed(1)} ms`)}
          {renderMetric('Max Latency', `${latency.max.toFixed(1)} ms`)}
        </View>

        {/* Acceptance Criteria */}
        <View style={styles.section}>
          <Text style={styles.sectionTitle}>Acceptance Criteria</Text>
          <View style={styles.criteriaBox}>
            <View style={styles.criteriaRow}>
              <Text style={styles.criteriaLabel}>Target: ≤150 ms (95th %ile)</Text>
              <Text style={[
                styles.criteriaStatus,
                latency.p95 <= 150 ? styles.criteriaPass : styles.criteriaFail,
              ]}>
                {latency.p95 <= 150 ? '✓ PASS' : '✗ FAIL'}
              </Text>
            </View>
            <View style={styles.criteriaRow}>
              <Text style={styles.criteriaLabel}>Target: ≥25 FPS</Text>
              <Text style={[
                styles.criteriaStatus,
                fps >= 25 ? styles.criteriaPass : styles.criteriaFail,
              ]}>
                {fps >= 25 ? '✓ PASS' : '✗ FAIL'}
              </Text>
            </View>
          </View>
        </View>

        {/* Device Information */}
        <View style={styles.section}>
          <Text style={styles.sectionTitle}>Device Information</Text>
          {renderMetric('Platform', deviceInfo.platform)}
          {renderMetric('OS Version', deviceInfo.osVersion)}
          {renderMetric('Device', deviceInfo.device)}
          {device && renderMetric('Camera', `${device.position} - ${device.name || 'Unknown'}`)}
        </View>

        {/* Actions */}
        <View style={styles.section}>
          <Text style={styles.sectionTitle}>Actions</Text>
          <TouchableOpacity
            style={styles.actionButton}
            onPress={() => {
              frameTimesRef.current = [];
              setLatency({
                current: 0,
                mean: 0,
                p95: 0,
                min: Infinity,
                max: 0,
              });
            }}
          >
            <Text style={styles.actionButtonText}>Reset Metrics</Text>
          </TouchableOpacity>
          <TouchableOpacity
            style={[styles.actionButton, styles.actionButtonSecondary]}
            onPress={() => {
              // Would export metrics to file
              console.log('Export metrics:', latency);
            }}
          >
            <Text style={styles.actionButtonText}>Export Metrics</Text>
          </TouchableOpacity>
        </View>

        {/* Legend */}
        <View style={styles.legend}>
          <Text style={styles.legendTitle}>Status Legend:</Text>
          <View style={styles.legendRow}>
            <View style={[styles.legendDot, { backgroundColor: '#4CAF50' }]} />
            <Text style={styles.legendText}>Good (&lt;100ms)</Text>
          </View>
          <View style={styles.legendRow}>
            <View style={[styles.legendDot, { backgroundColor: '#FF9800' }]} />
            <Text style={styles.legendText}>Warning (100-150ms)</Text>
          </View>
          <View style={styles.legendRow}>
            <View style={[styles.legendDot, { backgroundColor: '#F44336' }]} />
            <Text style={styles.legendText}>Error (&gt;150ms)</Text>
          </View>
        </View>
      </ScrollView>
    </View>
  );
};

const styles = StyleSheet.create({
  container: {
    flex: 1,
    backgroundColor: '#f5f5f5',
  },
  previewContainer: {
    height: 200,
    backgroundColor: 'black',
    position: 'relative',
  },
  previewOverlay: {
    position: 'absolute',
    top: 8,
    left: 8,
    backgroundColor: 'rgba(0, 0, 0, 0.7)',
    paddingHorizontal: 12,
    paddingVertical: 6,
    borderRadius: 4,
  },
  previewText: {
    color: 'white',
    fontSize: 12,
    fontWeight: '600',
  },
  errorText: {
    color: '#666',
    fontSize: 16,
    textAlign: 'center',
    marginTop: 50,
  },
  content: {
    flex: 1,
  },
  section: {
    backgroundColor: 'white',
    marginTop: 16,
    padding: 16,
  },
  sectionTitle: {
    fontSize: 18,
    fontWeight: '600',
    marginBottom: 16,
  },
  metricRow: {
    flexDirection: 'row',
    justifyContent: 'space-between',
    alignItems: 'center',
    paddingVertical: 8,
    borderBottomWidth: StyleSheet.hairlineWidth,
    borderBottomColor: '#e0e0e0',
  },
  metricLabel: {
    fontSize: 16,
    color: '#333',
  },
  metricValue: {
    fontSize: 16,
    fontWeight: '600',
    color: '#666',
  },
  metricGood: {
    color: '#4CAF50',
  },
  metricWarning: {
    color: '#FF9800',
  },
  metricError: {
    color: '#F44336',
  },
  criteriaBox: {
    backgroundColor: '#f9f9f9',
    padding: 12,
    borderRadius: 8,
  },
  criteriaRow: {
    flexDirection: 'row',
    justifyContent: 'space-between',
    alignItems: 'center',
    paddingVertical: 8,
  },
  criteriaLabel: {
    fontSize: 14,
    color: '#333',
  },
  criteriaStatus: {
    fontSize: 14,
    fontWeight: '600',
  },
  criteriaPass: {
    color: '#4CAF50',
  },
  criteriaFail: {
    color: '#F44336',
  },
  actionButton: {
    backgroundColor: '#007AFF',
    padding: 16,
    borderRadius: 8,
    alignItems: 'center',
    marginBottom: 12,
  },
  actionButtonSecondary: {
    backgroundColor: '#666',
  },
  actionButtonText: {
    color: 'white',
    fontSize: 16,
    fontWeight: '600',
  },
  legend: {
    padding: 16,
    backgroundColor: 'white',
    marginTop: 16,
    marginBottom: 32,
  },
  legendTitle: {
    fontSize: 14,
    fontWeight: '600',
    marginBottom: 8,
    color: '#333',
  },
  legendRow: {
    flexDirection: 'row',
    alignItems: 'center',
    paddingVertical: 4,
  },
  legendDot: {
    width: 12,
    height: 12,
    borderRadius: 6,
    marginRight: 8,
  },
  legendText: {
    fontSize: 14,
    color: '#666',
  },
});

export default DiagnosticsScreen;
