#ifndef PROJECT_INIT_H
#define PROJECT_INIT_H

#include "utils.h"

void setup_intl()
{
    printf("\n📦 Setting up Internationalization (intl)...\n");
    system("flutter pub add intl");
    system("flutter pub add flutter_localizations --sdk=flutter");    
    char *l10n_content = 
        "arb-dir: lib/l10n/arb\n"
        "output-dir: lib/l10n/gen/\n"
        "template-arb-file: app_en.arb\n"
        "output-localization-file: app_localizations.dart\n"
        "nullable-getter: false\n";
    create_file("l10n.yaml", l10n_content);
    make_dir("lib/l10n");
    make_dir("lib/l10n/arb");
    create_file("lib/l10n/arb/app_en.arb", "{\n  \"helloWorld\": \"Hello World\"\n}\n");

    // Recordatorio para el pubspec.yaml
    char *pubspec_intl_note = 
        "\n# Remember to enable generate: true in your pubspec.yaml under the flutter section:\n"
        "# flutter:\n"
        "#   generate: true\n";
    append_to_file("pubspec.yaml", pubspec_intl_note);
    
    printf("\n✅ Internationalization setup complete.\n");
}

void setup_launcher_icons()
{
    printf("\n📦 Setting up Launcher Icons...\n");
    system("flutter pub add flutter_launcher_icons");
    system("dart run flutter_launcher_icons:generate");
    make_dir("assets");
    make_dir("assets/icon/");
    char *simple_append = 
        "\n# Add this to your flutter section:\n"
        "# assets:\n"
        "#   - assets/icon/\n\n"
        "# Command to generate icons:\n"
        "# dart run flutter_launcher_icons\n";

    append_to_file("pubspec.yaml", simple_append);
}

void setup_native_splash()
{
    printf("\n📦 Setting up Native Splash...\n");
    system("flutter pub add flutter_native_splash");
    char *splash_file_content = 
        "flutter_native_splash:\n"
        "  color: \"#42a5f5\"\n"
        "  image: assets/splash/splash.png\n"
        "  fullscreen: true\n"
        "  android_12:\n"
        "    color: \"#42a5f5\"\n"
        "    image: assets/splash.png\n"
        "    icon_background_color: \"#111111\"\n";

    create_file("flutter_native_splash.yaml", splash_file_content);

    // 3. Append assets path and the specific command to pubspec.yaml
    char *pubspec_append = 
        "\n# Add this splash asset to your flutter section:\n"
        "# assets:\n"
        "#   - assets/splash/\n\n"
        "# Command to generate splash screen from external file:\n"
        "# dart run flutter_native_splash:create --path=flutter_native_splash.yaml\n";

    append_to_file("pubspec.yaml", pubspec_append);

    // 4. Ensure assets directory exists
    make_dir("assets/splash");
}

#endif