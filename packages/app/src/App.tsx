import React, { useEffect } from 'react';
import { NavigationContainer } from '@react-navigation/native';
import { createStackNavigator } from '@react-navigation/stack';
import { GestureHandlerRootView } from 'react-native-gesture-handler';
import { SafeAreaProvider } from 'react-native-safe-area-context';
import { Camera } from 'react-native-vision-camera';

import CameraScreen from './screens/CameraScreen';
import CalibrationScreen from './screens/CalibrationScreen';
import SettingsScreen from './screens/SettingsScreen';
import SimulationEnhanceScreen from './screens/SimulationEnhanceScreen';
import DiagnosticsScreen from './screens/DiagnosticsScreen';

export type RootStackParamList = {
  Camera: undefined;
  Calibration: undefined;
  Settings: undefined;
  SimulationEnhance: undefined;
  Diagnostics: undefined;
};

const Stack = createStackNavigator<RootStackParamList>();

const App: React.FC = () => {
  useEffect(() => {
    // Request camera permissions on mount
    Camera.requestCameraPermission();
  }, []);

  return (
    <GestureHandlerRootView style={{ flex: 1 }}>
      <SafeAreaProvider>
        <NavigationContainer>
          <Stack.Navigator
            initialRouteName="Camera"
            screenOptions={{
              headerStyle: {
                backgroundColor: '#1a1a1a',
              },
              headerTintColor: '#fff',
              headerTitleStyle: {
                fontWeight: 'bold',
              },
            }}
          >
            <Stack.Screen 
              name="Camera" 
              component={CameraScreen}
              options={{ title: 'Color Assist' }}
            />
            <Stack.Screen 
              name="Calibration" 
              component={CalibrationScreen}
              options={{ title: 'Calibration' }}
            />
            <Stack.Screen 
              name="Settings" 
              component={SettingsScreen}
              options={{ title: 'Settings' }}
            />
            <Stack.Screen 
              name="SimulationEnhance" 
              component={SimulationEnhanceScreen}
              options={{ title: 'Simulation & Enhancement' }}
            />
            <Stack.Screen 
              name="Diagnostics" 
              component={DiagnosticsScreen}
              options={{ title: 'Diagnostics' }}
            />
          </Stack.Navigator>
        </NavigationContainer>
      </SafeAreaProvider>
    </GestureHandlerRootView>
  );
};

export default App;
