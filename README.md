# University ERP Data Query System

A lightweight, modular backend system for managing and querying student academic records using Object-Oriented Programming principles in C++.

## 📋 Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Project Structure](#project-structure)
- [Prerequisites](#prerequisites)
- [Installation & Setup](#installation--setup)
- [Usage](#usage)
- [Data Format](#data-format)
- [Architecture](#architecture)
- [Build System](#build-system)
- [Contributing](#contributing)

## 🎯 Overview

This project implements a University ERP backend module designed to efficiently manage and query student academic data. The system loads data from CSV files, constructs object-oriented data models, and provides a powerful query interface for data retrieval and analysis.

**Key Highlights:**
- Clean separation of concerns with modular design
- Efficient parallel sorting algorithms for large datasets
- File-driven data ingestion from CSV
- Type-safe object models with full encapsulation
- Interactive query interface

## ✨ Features

### Data Management
- **CSV Import**: Seamless loading of student records from CSV files
- **Object Models**: Type-safe representation of students and courses
- **Data Validation**: Built-in checks during data ingestion

### Query Operations
- Search students by roll number
- Filter by academic branch
- Find students enrolled in specific courses
- Track students by enrollment year
- List all students with complete details
- Sort results by various criteria

### Performance
- **Parallel Sorting**: Multi-threaded sorting for large datasets
- **Efficient Lookup**: Optimized data structures for fast queries
- **Memory Management**: Smart resource handling

## 📁 Project Structure

```
Assignment4/
├── Makefile                    # Build configuration
├── students.csv                # Sample student data
├── README.md                   # This file
│
├── includes/                   # Header files
│   ├── Learner.h              # Student model definition
│   ├── CourseModel.h          # Course data structure
│   ├── CSVLoader.h            # CSV parsing interface
│   ├── QueryEngine.h          # Query operations interface
│   └── ParallelSorter.h       # Multi-threaded sorting utility
│
└── src/                        # Implementation files
    ├── main.cpp               # Program entry point
    ├── CSVLoader.cpp          # CSV loading implementation
    └── QueryEngine.cpp        # Query logic implementation
```

### Directory Breakdown

**`includes/`** - All class declarations and interfaces
- `Learner.h`: Student entity with academic history
- `CourseModel.h`: Course enrollment representation
- `CSVLoader.h`: Data ingestion and parsing
- `QueryEngine.h`: Search and filter operations
- `ParallelSorter.h`: Concurrent sorting algorithms

**`src/`** - Implementation and business logic
- `main.cpp`: User interaction and program flow
- `CSVLoader.cpp`: CSV parsing and model construction
- `QueryEngine.cpp`: Query execution and data retrieval

## 🔧 Prerequisites

- **Compiler**: GCC/G++ with C++17 support or higher
- **Build Tool**: GNU Make
- **Operating System**: Linux, macOS, or Windows (with MinGW)
- **Memory**: Minimum 512MB RAM (more for large datasets)

### Compiler Verification

```bash
g++ --version
# Should show version 7.0 or higher for C++17 support
```

## 🚀 Installation & Setup

### 1. Clone or Download the Project

```bash
cd Assignment4
```

### 2. Verify Project Structure

Ensure all files are present:

```bash
ls -R
# Should show includes/, src/, Makefile, students.csv
```

### 3. Compile the Project

```bash
make
```

Expected output:
```
Compiling main.cpp...
Compiling CSVLoader.cpp...
Compiling QueryEngine.cpp...
Linking tracker...
Build successful!
```

### 4. Verify Build

```bash
ls -l tracker
# Should show the compiled executable
```

### 5. Clean Build (Optional)

To remove compiled files:

```bash
make clean
```

## 💻 Usage

### Running the Application

```bash
./tracker
```

### Interactive Menu

Upon execution, you'll see options like:

```
=== University ERP Query System ===
1. Load Student Data
2. Search by Roll Number
3. Filter by Branch
4. Find Students in Course
5. List Students by Year
6. Display All Students
7. Sort Students
8. Exit

Enter your choice:
```

### Example Workflow

1. **Load Data**: Select option 1 to load `students.csv`
2. **Query**: Choose any query option (2-6)
3. **Sort**: Use option 7 for sorted output
4. **Exit**: Select option 8 to quit

### Command-Line Arguments (if implemented)

```bash
./tracker --file students.csv --query branch --value "Computer Science"
```

## 📊 Data Format

### Input CSV Structure

The `students.csv` file should follow this format:

```csv
RollNo,Name,Branch,StartYear,CurrentCourses,PreviousCourses
2021001,John Doe,Computer Science,2021,DS;ALGO;OS,MATH;PHYSICS
2021002,Jane Smith,Electrical,2021,CIRCUITS;SIGNALS,MATH;CHEM
2022015,Bob Johnson,Mechanical,2022,THERMO;FLUIDS,PHYSICS;MATH
```

### Field Descriptions

| Field | Type | Description | Example |
|-------|------|-------------|---------|
| RollNo | String/Integer | Unique student identifier | 2021001 |
| Name | String | Full name of student | John Doe |
| Branch | String | Academic department | Computer Science |
| StartYear | Integer | Year of enrollment | 2021 |
| CurrentCourses | String (semicolon-separated) | Active enrollments | DS;ALGO;OS |
| PreviousCourses | String (semicolon-separated) | Completed courses | MATH;PHYSICS |

### Data Constraints

- Roll numbers must be unique
- Start year should be valid (e.g., 2000-2030)
- Course codes separated by semicolons (;)
- No commas in name or course fields

## 🏗️ Architecture

### Design Principles

1. **Data Abstraction**: Models expose only essential interfaces
2. **Encapsulation**: Private data with public accessors
3. **Separation of Concerns**: Distinct modules for loading, querying, sorting
4. **Single Responsibility**: Each class has one clear purpose

### Class Hierarchy

```
Learner (Student Model)
├── Private: rollNo, name, branch, year, courses
└── Public: getters, setters, enrollment methods

CourseModel (Course Representation)
├── Private: courseCode, courseName, credits
└── Public: accessors and validators

CSVLoader (Data Ingestion)
├── Private: file handling, parsing logic
└── Public: loadData(), validate()

QueryEngine (Search Operations)
├── Private: data storage, indices
└── Public: search(), filter(), sort()

ParallelSorter (Concurrent Sorting)
├── Private: thread management, partitioning
└── Public: parallelSort()
```

### Data Flow

```
CSV File → CSVLoader → Learner Objects → QueryEngine → Results
                            ↓
                      CourseModel Objects
```

## 🔨 Build System

### Makefile Targets

```bash
make          # Default: compile all
make clean    # Remove compiled files
make rebuild  # Clean + compile
make run      # Compile and execute
```

### Compilation Flags

The Makefile uses:
- `-std=c++17`: Enable C++17 features
- `-Wall`: Show all warnings
- `-O2`: Optimization level 2
- `-pthread`: Enable threading support

### Custom Build

```bash
g++ -std=c++17 -Wall -O2 -pthread -Iincludes \
    src/main.cpp src/CSVLoader.cpp src/QueryEngine.cpp \
    -o tracker
```

## 🧪 Testing

### Sample Queries

1. **Find student by roll number**:
   - Input: 2021001
   - Expected: Student details with courses

2. **Filter by branch**:
   - Input: Computer Science
   - Expected: All CS students

3. **Course enrollment**:
   - Input: DS (Data Structures)
   - Expected: Students taking DS

### Performance Testing

For large datasets (10,000+ records):
- Load time should be < 2 seconds
- Query response < 100ms
- Parallel sort 3-5x faster than sequential

## 🤝 Contributing

Contributions are welcome! Please follow these guidelines:

1. Fork the repository
2. Create a feature branch
3. Follow existing code style
4. Add tests for new features
5. Update documentation
6. Submit a pull request

### Code Style

- Use 4 spaces for indentation
- Class names in PascalCase
- Methods in camelCase
- Constants in UPPER_CASE
- Comment complex logic

## 📝 License

This project is created for academic purposes as part of Assignment 4.

## 👥 Authors

- Assignment 4 Development Team

## 🐛 Known Issues

- Large CSV files (>100MB) may require increased memory
- Windows compatibility requires MinGW with pthread support
- Unicode characters in names may need special handling

## 📞 Support

For issues or questions:
1. Check existing documentation
2. Review sample CSV format
3. Verify compiler compatibility
4. Contact course instructors

---

**Last Updated**: November 2024  
**Version**: 1.0.0
