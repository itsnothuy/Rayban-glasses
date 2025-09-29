import React from 'react';
import {
  StyleSheet,
  View,
  Text,
  Switch,
  ScrollView,
  TouchableOpacity,
} from 'react-native';
import { useSettings } from '../state/settings';

const SettingsScreen: React.FC = () => {
  const { settings, updateSetting, resetSettings } = useSettings();

  const renderSection = (title: string, children: React.ReactNode) => (
    <View style={styles.section}>
      <Text style={styles.sectionTitle}>{title}</Text>
      {children}
    </View>
  );

  const renderToggle = (
    label: string,
    value: boolean,
    onToggle: (value: boolean) => void
  ) => (
    <View style={styles.row}>
      <Text style={styles.label}>{label}</Text>
      <Switch
        value={value}
        onValueChange={onToggle}
        trackColor={{ false: '#767577', true: '#81b0ff' }}
        thumbColor={value ? '#007AFF' : '#f4f3f4'}
      />
    </View>
  );

  return (
    <ScrollView style={styles.container}>
      {renderSection('Output', (
        <>
          {renderToggle(
            'HUD Display (if available)',
            settings.hudEnabled,
            (value) => updateSetting('hudEnabled', value)
          )}
          {renderToggle(
            'Text-to-Speech',
            settings.ttsEnabled,
            (value) => updateSetting('ttsEnabled', value)
          )}
        </>
      ))}

      {renderSection('Performance', (
        <>
          <View style={styles.row}>
            <Text style={styles.label}>Resolution</Text>
            <TouchableOpacity
              style={styles.picker}
              onPress={() => {
                const newRes = settings.resolution === '720p' ? '1080p' : '720p';
                updateSetting('resolution', newRes);
              }}
            >
              <Text style={styles.pickerText}>{settings.resolution}</Text>
            </TouchableOpacity>
          </View>
          <View style={styles.row}>
            <Text style={styles.label}>Frame Rate</Text>
            <TouchableOpacity
              style={styles.picker}
              onPress={() => {
                const newFps = settings.frameRate === 30 ? 60 : 30;
                updateSetting('frameRate', newFps as 30 | 60);
              }}
            >
              <Text style={styles.pickerText}>{settings.frameRate} fps</Text>
            </TouchableOpacity>
          </View>
        </>
      ))}

      {renderSection('Color Naming', (
        <>
          {renderToggle(
            'Show Delta E',
            settings.showDeltaE,
            (value) => updateSetting('showDeltaE', value)
          )}
          <View style={styles.row}>
            <Text style={styles.label}>Uncertainty Threshold</Text>
            <Text style={styles.value}>{settings.uncertaintyThreshold.toFixed(1)}</Text>
          </View>
          <View style={styles.row}>
            <Text style={styles.label}>Palette Size</Text>
            <Text style={styles.value}>{settings.paletteSize} colors</Text>
          </View>
        </>
      ))}

      {renderSection('Enhancement', (
        <>
          <View style={styles.row}>
            <Text style={styles.label}>Daltonization Strength</Text>
            <Text style={styles.value}>{(settings.daltonizationStrength * 100).toFixed(0)}%</Text>
          </View>
          {renderToggle(
            'Preserve Luminance',
            settings.preserveLuminance,
            (value) => updateSetting('preserveLuminance', value)
          )}
          <View style={styles.row}>
            <Text style={styles.label}>Temporal Smoothing</Text>
            <Text style={styles.value}>{settings.temporalSmoothingWindow.toFixed(1)}s</Text>
          </View>
        </>
      ))}

      {renderSection('Accessibility', (
        <>
          <View style={styles.row}>
            <Text style={styles.label}>Text Size</Text>
            <TouchableOpacity
              style={styles.picker}
              onPress={() => {
                const sizes: Array<'normal' | 'large' | 'extra-large'> = 
                  ['normal', 'large', 'extra-large'];
                const currentIndex = sizes.indexOf(settings.textSize);
                const nextIndex = (currentIndex + 1) % sizes.length;
                updateSetting('textSize', sizes[nextIndex]);
              }}
            >
              <Text style={styles.pickerText}>{settings.textSize}</Text>
            </TouchableOpacity>
          </View>
          {renderToggle(
            'High Contrast UI',
            settings.highContrastUI,
            (value) => updateSetting('highContrastUI', value)
          )}
          {renderToggle(
            'Haptic Feedback',
            settings.hapticFeedback,
            (value) => updateSetting('hapticFeedback', value)
          )}
        </>
      ))}

      {renderSection('Privacy', (
        <View style={styles.infoBox}>
          <Text style={styles.infoText}>
            All processing happens on-device. No frames are sent to servers.
          </Text>
        </View>
      ))}

      <View style={styles.section}>
        <TouchableOpacity style={styles.resetButton} onPress={resetSettings}>
          <Text style={styles.resetButtonText}>Reset to Defaults</Text>
        </TouchableOpacity>
      </View>

      <View style={styles.footer}>
        <Text style={styles.footerText}>Color Assist v0.1.0</Text>
        <Text style={styles.footerText}>Privacy-preserving on-device color vision assistance</Text>
      </View>
    </ScrollView>
  );
};

const styles = StyleSheet.create({
  container: {
    flex: 1,
    backgroundColor: '#f5f5f5',
  },
  section: {
    backgroundColor: 'white',
    marginVertical: 8,
    paddingVertical: 12,
  },
  sectionTitle: {
    fontSize: 13,
    fontWeight: '600',
    color: '#666',
    textTransform: 'uppercase',
    paddingHorizontal: 16,
    paddingBottom: 8,
  },
  row: {
    flexDirection: 'row',
    justifyContent: 'space-between',
    alignItems: 'center',
    paddingHorizontal: 16,
    paddingVertical: 12,
    borderBottomWidth: StyleSheet.hairlineWidth,
    borderBottomColor: '#e0e0e0',
  },
  label: {
    fontSize: 16,
    color: '#333',
  },
  value: {
    fontSize: 16,
    color: '#666',
  },
  picker: {
    backgroundColor: '#f0f0f0',
    paddingHorizontal: 12,
    paddingVertical: 6,
    borderRadius: 6,
  },
  pickerText: {
    fontSize: 14,
    color: '#007AFF',
  },
  infoBox: {
    backgroundColor: '#e8f4fd',
    padding: 12,
    marginHorizontal: 16,
    marginVertical: 8,
    borderRadius: 8,
  },
  infoText: {
    fontSize: 14,
    color: '#0066cc',
  },
  resetButton: {
    margin: 16,
    padding: 16,
    backgroundColor: '#ff3b30',
    borderRadius: 8,
    alignItems: 'center',
  },
  resetButtonText: {
    color: 'white',
    fontSize: 16,
    fontWeight: '600',
  },
  footer: {
    padding: 20,
    alignItems: 'center',
  },
  footerText: {
    fontSize: 12,
    color: '#999',
    marginBottom: 4,
  },
});

export default SettingsScreen;
