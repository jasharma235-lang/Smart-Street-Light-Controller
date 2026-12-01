#include <iostream>
#include <iomanip>
using namespace std;
class LightFixture 
{
protected:
    int brightness; 
    int wattage;    
public:
    LightFixture(int watt = 100) : brightness(0), wattage(watt) {
    
    }
    virtual void control(int hour, bool motion) = 0;
    virtual void describe(int hour, bool motion) = 0;
    virtual ~LightFixture() {}

    int getBrightness() 
    {
         return brightness; 
    }
    int getWattage()
     {
         return wattage; 
        }
};
class MotionSensor {
protected:
    const int detectionRange;
    const int sensitivity;
public:
    MotionSensor(int range = 10, int sens = 80)
        : detectionRange(range), sensitivity(sens) {}
    virtual void control(int hour, bool motion) = 0;
    virtual void describe(int hour, bool motion) = 0;
    virtual ~MotionSensor() {}

    bool detectMotion(bool motion)
     {
         return motion;
     }
};
class SmartLight : public LightFixture, public MotionSensor {
private:
    int poleNumber;
    double savedEnergy;
public:
    SmartLight(int pole, int watt, int range = 10, int sens = 80)
        : LightFixture(watt), MotionSensor(range, sens),
          poleNumber(pole), savedEnergy(0) {}
    void control(int hour, bool motion) override
     {
        if (hour >= 6 && hour < 18)
         {
            brightness = 0; 
        } else
         {
            if (detectMotion(motion))
                brightness = 100;
            else
                brightness = 20;  
        }
    }

    void describe(int hour, bool motion) override 
    {
        cout << "Hour " << hour
             << " | Motion: " << (motion ? "YES" : "NO")
             << " | Pole " << poleNumber
             << " | Brightness: " << brightness << "%"
             << " | Power: " << wattage << "W" << endl;
    }

    double normalEnergy(int hour) 
    {
        if (hour >= 6 && hour < 18) return 0; 
        return wattage / 1000.0; 
    }

    double smartEnergy()
     {
        return (wattage * brightness / 100.0) / 1000.0;
    }

    void addSaving(int hour) {
        savedEnergy += (normalEnergy(hour) - smartEnergy());
    }

    double getSavedEnergy()
     { 
        return savedEnergy; 
    }
    int getPoleNumber() 
    { 
        return poleNumber;
     }
};

class StreetLightNetwork {
private:
    SmartLight lights[3];
public:
    StreetLightNetwork()
        : lights{ SmartLight(1, 100), SmartLight(2, 120), SmartLight(3, 150) } {}

    void simulate()
     {
        bool movement[3][24] = {false};


        movement[0][20] = true; 
        movement[0][22] = true;
        movement[1][19] = true; 
        movement[1][23] = true;
        movement[2][21] = true;

        double totalNormal = 0, totalSmart = 0;

        cout << "===== SMART STREET LIGHT SYSTEM =====" << endl;

        for (int hour = 0; hour < 24; hour++) {
            for (int i = 0; i < 3; i++) {
                bool motion = movement[i][hour];

                LightFixture* ptr = &lights[i];
                ptr->control(hour, motion);
                ptr->describe(hour, motion);

                totalNormal += lights[i].normalEnergy(hour);
                totalSmart += lights[i].smartEnergy();
                lights[i].addSaving(hour);
            }
        }

        double saved = totalNormal - totalSmart;
        double percent = (saved / totalNormal) * 100;

        cout << "===== ENERGY REPORT =====" << endl;
        cout << fixed << setprecision(2);
        for (int i = 0; i < 3; i++) {
            cout << "Pole " << lights[i].getPoleNumber()
                 << " saved: " << lights[i].getSavedEnergy() << " kWh" << endl;
        }
        cout << "Normal Energy: " << totalNormal << " kWh" << endl;
        cout << "Smart Energy: " << totalSmart << " kWh" << endl;
        cout << "Energy Saved: " << saved << " kWh" << endl;
        cout << "Saving Percentage: " << percent << "%" << endl;
    }
};

int main() 
{
    StreetLightNetwork network;
    network.simulate();
    return 0;
}