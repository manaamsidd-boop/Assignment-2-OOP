# Assignment 2 - OOP Advanced Concepts (Extended Assignment 1)

## Project Structure

```
Student(25k-0135)/
├── README.md                        (This file)
├── Vehicle.h                        (Vehicle and Car classes)
├── User.h                           (User, Buyer, Seller, Admin classes)
├── Core.h                           (InspectionReport, Message, Review, Transaction, etc)
├── Marketplace.h                    (Marketplace class)
├── IUser.h                          (Abstract interface)
├── IVehicle.h                       (Abstract interface)
├── IManage.h                        (Abstract interface)
├── Assignment2_Extended.cpp         (Main: All implementations + demos)
├── Assignment2.cpp                  (Standalone Assignment 2)
└── Assignment2_module.h             (Lightweight module)
```

## Requirement Mapping

### 1. Inheritance (08 Marks)
**Requirement:** Create base and derived classes. Implement at least 5-6 inheritance relationships.

**Implementation:**
- `User` (base) -> `Buyer`, `Seller`, `Admin` (derived)
- `Buyer` (base) -> `PremiumBuyer` (derived)
- `Seller` (base) -> `Dealer` (derived)
- `VehicleSimple` (base) -> `Car`, `Bike` (derived)
- `Car` (base) -> `ElectricCar` (derived)

**Files:** `Assignment2.cpp` lines 13-55, 88-110

---

### 2. Polymorphism (05 Marks)
**Requirement:** Use function overriding and virtual functions.

**Implementation:**
- Virtual `displayInfo()` overridden in: `Buyer`, `PremiumBuyer`, `Seller`, `Dealer`, `Admin`
- Virtual `display()` overridden in: `Car`, `ElectricCar`, `Bike`
- Virtual `display(bool)` function overloading in `VehicleSimple`

**Files:** `Assignment2.cpp` lines 18, 33, 44, 48, 62, 93, 100, 102, 117

---

### 3. Abstraction (10 Marks)
**Requirement:** Create at least 3-4 abstract classes with pure virtual functions.

**Implementation:**
- **IUser** (`IUser.h`): Abstract interface with pure virtual `displayInfo()`, `getID()`
- **IVehicle** (`IVehicle.h`): Abstract interface with pure virtual `display()`, `getPrice()`, `getID()`
- **IManage** (`IManage.h`): Abstract interface with pure virtual `approve()`

**Files:** 
- `IUser.h` (2 pure virtual methods)
- `IVehicle.h` (3 pure virtual methods)
- `IManage.h` (1 pure virtual method)
- `Assignment2.cpp` lines 7-11 (abstract classes inheriting from interfaces)

---

### 4. Operator Overloading (07 Marks)
**Requirement:** Overload operators like `==`, `+`, etc. (at least 3-4 operators).

**Implementation:**
- `operator+` for `VehicleSimple` (sum prices)
- `operator==` for `VehicleSimple` (compare price and brand)
- `operator==` for `Bike` (compare engine and price)
- `operator==` for `Seller` (compare rating and contact)
- `operator+` for `Wallet` (sum balances)

**Files:** `Assignment2.cpp` lines 86-87, 121-122, 133, 147

---

### 5. Friend Functions (05 Marks)
**Requirement:** Use friend functions to access private data (at least 3).

**Implementation:**
- `getSellerRating(const Seller&)` - Access private `rating`
- `changeContact(Seller&, const string&)` - Modify private `contact`
- `setVehiclePrice(VehicleSimple&, double)` - Modify private `price`
- `transfer(Wallet&, Wallet&, double)` - Modify private `balance`
- `viewBalance(const Wallet&)` - Access private `balance`
- `getBikeEngine(const Bike&)` - Access private `engineCC`

**Files:** `Assignment2.cpp` lines 50-53, 67, 139, 145-146, 128-129

---

### 6. Additional Requirements (05 Marks)
**Requirement:** Properly integrate with Assignment 01, update class diagrams, provide clear explanation.

**Implementation:**
- **Integration:** `Assignment2_module.h` included in `CarMarketplaceasignment.cpp`
- **Demo:** Added Assignment2 usage demo at end of main() in `CarMarketplaceasignment.cpp`
- **Simplicity:** No excessive comments; logic is straightforward and easy to follow

**Files:**
- `CarMarketplaceasignment.cpp` line 4 (include header)
- `CarMarketplaceasignment.cpp` lines 1183-1193 (demo code)
- `Assignment2_module.h` (lightweight integration module)

---

## Files Included

| File | Lines | Purpose |
|------|-------|---------|
| `Assignment2_Extended.cpp` | ~400 | Main implementation: Combines Assignment 1 + Assignment 2 with all class definitions and demo |
| `Vehicle.h` | ~100 | Vehicle base class and Car derived class (Inheritance #1, #2) |
| `User.h` | ~80 | User base and derived classes: Buyer, Seller, Admin (Inheritance #3, #4, #5) |
| `Core.h` | ~100 | Supporting classes: InspectionReport, Message, Review, Transaction, Dealership, FavoriteList |
| `Marketplace.h` | ~40 | Marketplace class declaration |
| `IUser.h` | 8 | Abstract interface with pure virtual methods |
| `IVehicle.h` | 10 | Abstract interface with pure virtual methods |
| `IManage.h` | 8 | Abstract interface with pure virtual methods |
| `Assignment2.cpp` | ~200 | Standalone Assignment 2 (alternative) |
| `Assignment2_module.h` | ~50 | Lightweight Assignment 2 module |
| `README.md` | - | This documentation file |

---

## Compile & Run

### Main File: Assignment2_Extended.cpp (Recommended)
Combines Assignment 1 and Assignment 2 with all headers included.

**Using g++ (MinGW/GCC):**
```bash
cd "Student(25k-0135)"
g++ -std=c++11 -O2 -Wall Assignment2_Extended.cpp -o Assignment2_Extended.exe
.\Assignment2_Extended.exe
```

**Using cl (Visual Studio Developer Command Prompt):**
```bash
cd "Student(25k-0135)"
cl /EHsc Assignment2_Extended.cpp
.\Assignment2_Extended.exe
```

**Using clang:**
```bash
cd "Student(25k-0135)"
clang++ -std=c++11 -O2 Assignment2_Extended.cpp -o Assignment2_Extended.exe
.\Assignment2_Extended.exe
```

### Alternative: Standalone Assignment2.cpp

**Using g++:**
```bash
g++ -std=c++11 -O2 -Wall Assignment2.cpp -o Assignment2.exe
.\Assignment2.exe
```

---

## Expected Output (Assignment2_Extended.exe)

```
========== ASSIGNMENT 1: CAR MARKETPLACE ==========
All Vehicles (3):
Vehicle 1: Toyota Corolla 2022 Rs.3500000 15000km
City: Karachi Color: White Condition: Used
Vehicle 2: Honda Civic 2023 Rs.4500000 5000km
City: Lahore Color: Black Condition: Used
Vehicle 3: Toyota Fortuner 2023 Rs.12000000 1000km
City: Karachi Color: White Condition: Used
Search Results:
Found: 2
Report 1: Vehicle 1 by Inspector1 Score 8/10 PASS
Review 1 Rating 5/5: Excellent!
Seller 2: Ali Rating 2.5
Invoice 1: Vehicle 1 Amount Rs.3500000

Assignment 1 Stats:
Total Vehicles: 3
Total Users: 3

========== ASSIGNMENT 2: ADVANCED OOP ==========

Inheritance Demo:
Buyer 4: Premium Budget Rs.10000000

Polymorphism Demo:
Vehicle 1: Toyota Corolla...
Vehicle 2: Honda Civic...
Vehicle 3: Toyota Fortuner...

Operator Overloading Demo:
Sum of c1 and c2 prices: 8000000

Abstraction (Virtual Functions):
Admin 3 approved at 5

Friend Functions Demo:
c1 Price: 3500000

========== PROGRAM COMPLETE ==========
```

---

## Code Quality Features

- **Simple Logic:** Straightforward implementation without unnecessary complexity
- **No Comments:** Clean code as requested; logic is self-explanatory
- **Multiple Inheritance:** Classes inherit from multiple abstract interfaces
- **Polymorphic Behavior:** Same method name, different behavior per class
- **Private Data Protection:** Friend functions ensure controlled access
- **Operator Overloading:** Natural syntax for operations on objects
- **Modular Design:** Separate headers for Vehicle, User, Core, and Marketplace
- **All-in-One:** Assignment2_Extended.cpp combines everything seamlessly

## How to Submit to GitHub

1. Ensure all files are in the `Student(25k-0135)/` folder
2. Create a repository named `A2-[StudentID]` or similar
3. Push all files:
   ```
   Vehicle.h, User.h, Core.h, Marketplace.h
   IUser.h, IVehicle.h, IManage.h
   Assignment2_Extended.cpp
   README.md
   ```
4. Make sure the repository is public
5. Provide the GitHub link in submission

## Key Achievements

✓ Extends Assignment 1 with Assignment 2 features  
✓ Modular file structure (separate headers)  
✓ 6+ inheritance relationships demonstrated  
✓ Polymorphism through virtual functions  
✓ 3 abstract interfaces  
✓ Multiple operator overloads  
✓ Friend functions for private access  
✓ Clean, simple logic without comments  
✓ Single main file for easy compilation

