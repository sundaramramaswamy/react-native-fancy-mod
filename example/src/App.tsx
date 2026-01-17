import { useState } from 'react';
import { Text, View, StyleSheet } from 'react-native';
import { multiply, FancyButton } from 'myfancymod';

const LABELS = ['Roses Are Red', 'Violets Are Blue', 'Dunno what to do! '];

export default function App() {
  const [currentIndex, setCurrentIndex] = useState(0);

  const handlePress = () => {
    setCurrentIndex((prevIndex) => (prevIndex + 1) % LABELS.length);
  };

  return (
    <View style={styles.container}>
      <Text>3 x 7 = {multiply(3, 7)}</Text>
      <FancyButton
        label={LABELS[currentIndex]}
        onFancyPress={handlePress}
        style={styles.xamlButton}
      />
    </View>
  );
}

const styles = StyleSheet.create({
  container: {
    flex: 1,
    alignItems: 'center',
    justifyContent:  'center',
  },
  xamlButton:  {
    margin: 16,
  },
});
