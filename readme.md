# 🚀 JC-Flutter-Gen

JC-Flutter-Gen is a lightweight CLI tool written in C that scaffolds feature-based Clean Architecture structures for Flutter projects.

It generates a modular feature structure divided into:

- Data layer
- Domain layer
- Presentation layer

It creates all necessary Flutter boilerplate and files to make the features work, including dependencies and service locator integration.

---

## 📸 Generated Structure Example

![Structure](assets/structure.png)

---

## 📦 What It Generates

Example command:

flutter-gen auth --bloc --all --data --domain --presentation

It can generate:

lib/
 └── features/
     └── auth/
         ├── data/
         ├── domain/
         ├── presentation/
         └── auth.dart

Depending on the flags used, it can generate:

### ✅ Data Layer
- Datasource (abstract + implementation)
- Model
- Repository implementation
- Barrel exports

### ✅ Domain Layer
- Entity (Equatable)
- Repository (abstract)
- Usecases folder
- Barrel exports

### ✅ Presentation Layer
- BLoC or Cubit (based on --bloc or --cubit)
- Freezed states (and events if BLoC)
- Pages folder
- Widgets folder
- Barrel exports

### ✅ Test Structure
- Mirrors the feature structure under /test
- Creates mock classes
- Prepares bloc_test setup
- Includes helper files

---

## ⚙️ Usage

### Generate a Feature

flutter-gen <feature_name> [flags]

Available flags:

- --all → Generate all layers and mirrored test
- --data → Generate only DATA layer
- --domain → Generate only DOMAIN layer
- --presentation → Generate only PRESENTATION layer
- --bloc → Use BLoC for presentation
- --cubit → Use Cubit for presentation
- --install-deps → Install/Update mandatory dependencies
- --build → Execute dart run build_runner build

---

### Initialize Project Utilities

flutter-gen init <tool>

Available tools:

- intl
- icons
- splash
- all

Init commands create the required structure and configuration files to avoid manual setup.

---

## 📚 Dependency Management

JC-Flutter-Gen manages dependencies through CLI flags instead of prompts:

- Use `--install-deps` to automatically install required dependencies:
  flutter pub add bloc flutter_bloc equatable get_it freezed_annotation bloc_test mocktail
  flutter pub add dev:build_runner dev:freezed

- Use `--build` to run build_runner:
  dart run build_runner build --delete-conflicting-outputs

Note:
- `--build` only has effect if the presentation layer is generated (BLoC/Cubit).
- Without `--install-deps`, JC-Flutter-Gen will not modify your pubspec.yaml.

---

## 🧩 Service Locator Integration

JC-Flutter-Gen integrates with GetIt using:

lib/core/services/locator/locator_service.dart

Behavior:

- If the locator file does NOT exist → it creates minimal boilerplate.
- If it exists → it appends a commented registry guide block for the generated feature.
- It does NOT overwrite existing configuration.

---

## ⚠️ Requirements

- Must be executed from the root of a Flutter project.
- The presence of pubspec.yaml is used to validate the Flutter project root.
- Works on:
  - macOS
  - Linux
  - Windows (uses _mkdir internally for directory support)

---

## 🔥 Why JC-Flutter-Gen?

Manual boilerplate:

- Wastes development time
- Causes architectural inconsistency
- Slows down scaling

JC-Flutter-Gen standardizes your feature structure so you can focus on business logic instead of repetitive setup.

---

## 🤝 Contributing

Pull requests are welcome. Improvements to structure, flags, templates, or CLI usability are encouraged.

---

## 📄 License

MIT License