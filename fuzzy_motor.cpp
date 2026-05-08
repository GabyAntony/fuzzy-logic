#include <fstream>
#include <iostream>
#include <string>
#include <vector>

struct triangular {
  float begin;
  float mid;
  float end;
};

class Variable {
private:
  triangular belongs[3]; // Guardamos los conjuntos definidos
  std::vector<float> values;

  float triangularFunction(float x, triangular T) {
    if (x <= T.begin || x >= T.end)
      return 0.0;
    if (x == T.mid)
      return 1.0;

    // Pendiente ascendente
    if (x > T.begin && x < T.mid) {
      return (x - T.begin) / (T.mid - T.begin);
    }
    // Pendiente descendente
    if (x > T.mid && x < T.end) {
      return (T.end - x) / (T.end - T.mid);
    }
    return 0.0;
  }

public:
  // Constructor para inicializar los conjuntos
  Variable(triangular b[3]) : values(3) {
    for (int i = 0; i < 3; i++)
      belongs[i] = b[i];
  }

  std::vector<float> calculate(float x) {
    // Usamos float porque el resultado es decimal
    for (int i = 0; i < 3; i++) {
      values[i] = triangularFunction(x, belongs[i]);
    }
    return values;
  }

  std::vector<float> getValues() { return values; }
};
void calculate(Variable &temperature, Variable &humidity, Variable &wind,
               float x, float y, float z) {
  temperature.calculate(x);
  humidity.calculate(y);
  wind.calculate(z);
}

void save(Variable &temperature, Variable &humidity, Variable &wind) {
  std::ofstream file("fuzy_logic_data.csv", std::ios::app);
  if (file.is_open()) {

    std::vector<float> temp_vals = temperature.getValues();
    std::vector<float> hum_vals = humidity.getValues();
    std::vector<float> wind_vals = wind.getValues();

    for (int i = 0; i < 3; i++) {
      file << temp_vals[i] << ",";
    }
    for (int i = 0; i < 3; i++) {
      file << hum_vals[i] << ",";
    }
    for (int i = 0; i < 3; i++) {
      file << wind_vals[i];
      if (i < 2)
        file << ",";
    }
    file << "\n";
    file.close();
    std::cout << "Data saved to fuzy_logic_data.csv\n";
  } else {
    std::cout << "Unable to open file\n";
  }
}
int main() {
  // Temperatura: fría (0-15), templada (10-25), caliente (20-40)
  triangular temp[3] = {
      {0, 0, 15},     // Fría
      {10, 17.5, 25}, // Templada
      {20, 40, 40}    // Caliente
  };
  Variable temperature(temp);

  // Humedad: baja (0-35), media (25-75), alta (65-100)
  triangular hum[3] = {
      {0, 0, 35},    // Baja
      {25, 50, 75},  // Media
      {65, 100, 100} // Alta
  };
  Variable humidity(hum);

  // Viento: débil (0-15), moderado (10-30), fuerte (25-50)
  triangular w[3] = {
      {0, 0, 15},   // Débil
      {10, 20, 30}, // Moderado
      {25, 40, 50}  // Fuerte
  };
  Variable wind(w);

  calculate(temperature, humidity, wind, 20.0, 60.0, 16.0);
  save(temperature, humidity, wind);
  return 0;
}
