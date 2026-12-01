# Smart Street-Light Controller (C++)


## 1. Introduction

Normal street lights stay at full brightness the whole night, even when nobody is on the road. This wastes a lot of electricity. A **smart street light** saves energy by changing its brightness automatically, using two things:

1. **Time of day:** lights stay OFF in the daytime and turn ON at night.
2. **Motion detection:** at night the light stays dim, and becomes fully bright only when a person or vehicle is nearby.

This project is a console-based C++ simulation of a small street-light network. It runs for 24 hours, shows what every pole does in every hour, and finally calculates how much energy was saved compared to a normal light.

## 2. Problem Statement

Design a simulation of smart street lights in which:

- A `SmartLight` class inherits from both `LightFixture` (brightness, wattage) and `MotionSensor` (detection range, sensitivity) using **multiple inheritance**.
- Brightness changes by time of day and motion detection.
- A **virtual** `describe()` function prints the status of each pole through **base-class pointers**.
- 24 hours are simulated with changing motion events.
- Energy saved is calculated against a light with fixed brightness.

## 3. Objectives

- To understand and apply multiple inheritance in C++.
- To use virtual functions and function overriding for runtime polymorphism.
- To use constructors, constant members and an array of objects in a practical problem.
- To show with numbers how smart control reduces energy use.

## 4. How the Lights Behave

| Time | Motion | Brightness | Reason |
|------|--------|------------|--------|
| 6 AM to 6 PM (day) | any | **0%** (OFF) | Sunlight is enough |
| 6 PM to 6 AM (night) | no | **20%** (DIM) | Safe minimum light |
| 6 PM to 6 AM (night) | yes | **100%** (FULL) | Someone is nearby |

## 5. OOP Concepts Used and Where

| Concept | Where it is used in the code |
|---------|------------------------------|
| **Multiple inheritance** | `class SmartLight : public LightFixture, public MotionSensor` |
| **Virtual functions** | `control()` and `describe()` are pure virtual in both base classes |
| **Function overriding** | `SmartLight` overrides `control()` and `describe()` using `override` |
| **Runtime polymorphism** | `LightFixture* ptr = &lights[i]; ptr->control(...); ptr->describe();` |
| **Constructors** | Default arguments in the base classes, parameterised constructor in `SmartLight` |
| **Constant members** | `const int detectionRange` and `const int sensitivity` in `MotionSensor` |
| **Array of objects** | `SmartLight lights[3]` inside `StreetLightNetwork` |
| **Virtual destructor** | Both base classes, so objects are cleaned up correctly |
| **Encapsulation** | Private data (`poleNumber`, `savedEnergy`) with getter functions |

## 6. Class Design

```
 LightFixture                         MotionSensor
 - brightness                         - const detectionRange
 - wattage                            - const sensitivity
 + control()  (pure virtual)          + control()  (pure virtual)
 + describe() (pure virtual)          + describe() (pure virtual)
        \                                  /
         \                                /
                    SmartLight
                    - poleNumber
                    - savedEnergy
                    + control()   (override)
                    + describe()  (override)
                    + normalEnergy(hour)
                    + smartEnergy()
                    + addSaving(hour)
                          |
                          | has 3 objects
                          v
                  StreetLightNetwork
                  - SmartLight lights[3]
                  + simulate()
```

### Class-wise explanation

**LightFixture:** represents the lamp. It stores `brightness` (0 to 100 %) and `wattage` (power of the lamp).

**MotionSensor:** represents the sensor. It stores `detectionRange` and `sensitivity` as **const** members, because a sensor's settings do not change while it works. `detectMotion()` returns whether movement was found.

**SmartLight:** inherits from both classes. It decides brightness in `control()`, prints its state in `describe()` and calculates its energy use.

**StreetLightNetwork:** holds 3 poles (100 W, 120 W and 150 W), defines the motion events and runs the 24-hour simulation.

## 7. How the Program Works (Step by Step)

1. `main()` creates a `StreetLightNetwork` object, which creates 3 smart poles.
2. `simulate()` fills a motion table `movement[pole][hour]` with the hours in which motion happens:
   - Pole 1: hours 20 and 22
   - Pole 2: hours 19 and 23
   - Pole 3: hour 21
3. For every hour (0 to 23) and every pole:
   - A base-class pointer `LightFixture*` points to the pole.
   - `control(hour, motion)` sets the brightness. This is **runtime polymorphism**: the `SmartLight` version runs.
   - `describe()` prints the status.
   - Normal-light energy and smart-light energy for that hour are added to the totals.
4. At the end, the energy report is printed.

## 8. Energy Calculation

Energy is calculated in **kWh** for each hour:

```
Smart light energy  = (wattage x brightness / 100) / 1000
Normal light energy = wattage / 1000   (only at night, 6 PM to 6 AM)
Saving              = Normal - Smart
Saving %            = (Total Normal - Total Smart) / Total Normal x 100
```

**Important point:** a normal light is also OFF in the daytime. So it is counted only for the 12 night hours. Counting it for all 24 hours would give a fake and inflated saving.

## 9. How to Run

```bash
g++ streetlight_fixed.cpp -o streetlight
./streetlight
```

Any C++11 (or newer) compiler works.

## 10. Sample Output

```
===== SMART STREET LIGHT SYSTEM =====
Hour  0 | Motion: NO  | Pole 1 | Brightness:  20% | Power: 100W
Hour  0 | Motion: NO  | Pole 2 | Brightness:  20% | Power: 120W
Hour  0 | Motion: NO  | Pole 3 | Brightness:  20% | Power: 150W
...
Hour 20 | Motion: YES | Pole 1 | Brightness: 100% | Power: 100W
Hour 20 | Motion: NO  | Pole 2 | Brightness:  20% | Power: 120W
Hour 20 | Motion: NO  | Pole 3 | Brightness:  20% | Power: 150W
...
===== ENERGY REPORT =====
Pole 1 saved: 0.80 kWh
Pole 2 saved: 0.96 kWh
Pole 3 saved: 1.32 kWh

Normal Energy: 4.44 kWh
Smart Energy:  1.36 kWh
Energy Saved:  3.08 kWh
Saving Percentage: 69.37%
```

## 11. Result Analysis

| Pole | Power | Normal light (kWh) | Smart light (kWh) | Saved (kWh) |
|------|-------|--------------------|-------------------|-------------|
| Pole 1 | 100 W | 1.20 | 0.40 | 0.80 |
| Pole 2 | 120 W | 1.44 | 0.48 | 0.96 |
| Pole 3 | 150 W | 1.80 | 0.48 | 1.32 |
| **Total** | | **4.44** | **1.36** | **3.08** |

**Example (Pole 1):** at night there are 12 hours. In 2 hours there is motion (100 W each) and in 10 hours there is none (20 W each). Smart energy = 2 x 0.100 + 10 x 0.020 = 0.40 kWh. A normal light would use 12 x 0.100 = 1.20 kWh. Saving = 0.80 kWh.

The higher the wattage of a pole, the more energy it saves, because the dim level cuts a larger amount of power.

## 12. Limitations

- Motion events are fixed in the code, not read from a real sensor.
- Only 3 poles are simulated.
- Weather, fog and seasonal changes in sunrise and sunset time are ignored.

## 13. Future Scope

- Read motion events randomly or from user input.
- Add a menu, so the user can test one pole or choose the hour.
- Save the energy report to a file.
- Connect to real sensor hardware (for example an Arduino or Raspberry Pi).
- Add exception handling for invalid pole numbers and hours.

## 14. Conclusion

This project shows how object oriented programming solves a real smart-city problem. **Multiple inheritance** let `SmartLight` combine the features of a lamp and a motion sensor in one class. **Virtual functions and overriding** let one base-class pointer control every pole and still run the correct `SmartLight` code, which is runtime polymorphism. **Constant members**, **constructors** and an **array of objects** kept the design safe and well organised.

The simulation proves that the idea works: for a 24-hour day with 3 poles, the smart system used only **1.36 kWh instead of 4.44 kWh**, saving **3.08 kWh (about 69%)**. If such lights are used across a whole city, they can save a large amount of electricity and cost, reduce carbon emissions and still keep roads safe, because the light becomes fully bright exactly when someone needs it. yeh check kro sahi hai