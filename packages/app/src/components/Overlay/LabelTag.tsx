import React from 'react';
import { StyleSheet, View, Text } from 'react-native';

interface LabelTagProps {
  name: string;
  deltaE: number;
  confidence: number;
  showDeltaE?: boolean;
}

const LabelTag: React.FC<LabelTagProps> = ({ 
  name, 
  deltaE, 
  confidence, 
  showDeltaE = false 
}) => {
  // Determine if color is uncertain
  const isUncertain = confidence < 0.5 || name.includes('uncertain');
  
  // Format display text
  const displayText = isUncertain ? `${name} (?)` : name;
  const deltaEText = showDeltaE ? ` ΔE: ${deltaE.toFixed(1)}` : '';
  
  return (
    <View style={styles.container}>
      <View style={[styles.tag, isUncertain && styles.uncertainTag]}>
        <Text style={[styles.text, isUncertain && styles.uncertainText]}>
          {displayText}{deltaEText}
        </Text>
      </View>
    </View>
  );
};

const styles = StyleSheet.create({
  container: {
    position: 'absolute',
    top: '50%',
    left: '50%',
    transform: [{ translateX: -75 }, { translateY: 50 }],
    width: 150,
    alignItems: 'center',
  },
  tag: {
    backgroundColor: 'rgba(0, 0, 0, 0.8)',
    paddingHorizontal: 16,
    paddingVertical: 8,
    borderRadius: 20,
    borderWidth: 1,
    borderColor: 'rgba(255, 255, 255, 0.3)',
  },
  uncertainTag: {
    backgroundColor: 'rgba(255, 165, 0, 0.8)',
    borderColor: 'rgba(255, 165, 0, 0.5)',
  },
  text: {
    color: 'white',
    fontSize: 16,
    fontWeight: '600',
    textAlign: 'center',
  },
  uncertainText: {
    color: 'white',
  },
});

export default LabelTag;
