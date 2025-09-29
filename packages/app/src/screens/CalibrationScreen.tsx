import React, { useState } from 'react';
import {
  StyleSheet,
  View,
  Text,
  TouchableOpacity,
  ScrollView,
} from 'react-native';
import { useNavigation } from '@react-navigation/native';
import { useCVDProfile } from '../state/cvdProfile';

const CalibrationScreen: React.FC = () => {
  const navigation = useNavigation();
  const { updateProfile } = useCVDProfile();
  const [step, setStep] = useState(0);
  const [results, setResults] = useState<{
    type: string;
    severity: number;
  }>({
    type: 'none',
    severity: 0,
  });

  const handleSave = async () => {
    await updateProfile({
      type: results.type as any,
      severity: results.severity,
      calibratedAt: new Date(),
    });
    navigation.goBack();
  };

  return (
    <ScrollView style={styles.container}>
      <View style={styles.content}>
        <Text style={styles.title}>Color Vision Calibration</Text>
        <Text style={styles.subtitle}>
          This quick test will help us customize the app for your color vision.
        </Text>
        
        <View style={styles.placeholder}>
          <Text style={styles.placeholderText}>
            Calibration tests will be implemented here
          </Text>
        </View>
        
        <TouchableOpacity style={styles.button} onPress={handleSave}>
          <Text style={styles.buttonText}>Save Profile</Text>
        </TouchableOpacity>
      </View>
    </ScrollView>
  );
};

const styles = StyleSheet.create({
  container: {
    flex: 1,
    backgroundColor: '#f5f5f5',
  },
  content: {
    padding: 20,
  },
  title: {
    fontSize: 24,
    fontWeight: 'bold',
    marginBottom: 8,
  },
  subtitle: {
    fontSize: 16,
    color: '#666',
    marginBottom: 32,
  },
  placeholder: {
    height: 300,
    backgroundColor: '#e0e0e0',
    borderRadius: 12,
    justifyContent: 'center',
    alignItems: 'center',
    marginBottom: 32,
  },
  placeholderText: {
    fontSize: 16,
    color: '#666',
  },
  button: {
    backgroundColor: '#007AFF',
    paddingVertical: 16,
    borderRadius: 8,
    alignItems: 'center',
  },
  buttonText: {
    color: 'white',
    fontSize: 18,
    fontWeight: '600',
  },
});

export default CalibrationScreen;
