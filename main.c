#include "utils.h"
#include "project_init.h"
#include "feature_gen.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("\n🚀 FLUTTER-GEN CLI\n");
        printf("Usage:\n");
        printf("  flutter-gen <feature_name> [--bloc | --cubit] [--data] [--domain] [--presentation] [--test] [--all] [--install-deps] [--build]\n");
        printf("  flutter-gen init <intl | icons | splash | all>\n\n");
        return 1;
    }

    if (!is_flutter_project())
    {
        printf("❌ Error: No pubspec.yaml found. Please run this in a Flutter project root.\n");
        return 1;
    }

    // --- COMMAND: INIT ---
    if (strcmp(argv[1], "init") == 0)
    {
        if (argc < 3)
        {
            printf("⚠️ Specify tool: intl, icons, splash, or all.\n");
            return 1;
        }
        char *tool = argv[2];
        if (strcmp(tool, "intl") == 0 || strcmp(tool, "all") == 0)
            setup_intl();
        if (strcmp(tool, "icons") == 0 || strcmp(tool, "all") == 0)
            setup_launcher_icons();
        if (strcmp(tool, "splash") == 0 || strcmp(tool, "all") == 0)
            setup_native_splash();
        printf("\n✅ Project initialization finished.\n\n");
        return 0;
    }

    // --- FEATURE GENERATION ---
    char *feature_name = argv[1];

    int use_bloc = 1;
    int has_data = 0, has_domain = 0, has_presentation = 0, has_test = 0;
    int install_deps = 0, run_build = 0;

    // Parse flags
    for (int i = 2; i < argc; i++)
    {
        if (strcmp(argv[i], "--cubit") == 0)
            use_bloc = 0;
        else if (strcmp(argv[i], "--data") == 0)
            has_data = 1;
        else if (strcmp(argv[i], "--domain") == 0)
            has_domain = 1;
        else if (strcmp(argv[i], "--presentation") == 0)
            has_presentation = 1;
        else if (strcmp(argv[i], "--test") == 0)
            has_test = 1;
        else if (strcmp(argv[i], "--all") == 0)
        {
            has_data = has_domain = has_presentation = has_test = 1;
        }
        else if (strcmp(argv[i], "--install-deps") == 0)
            install_deps = 1;
        else if (strcmp(argv[i], "--build") == 0)
            run_build = 1;
    }

    printf("\n🛠  Generating Feature: %s (%s)...\n", feature_name, use_bloc ? "BLOC" : "CUBIT");

    // Carpetas base
    make_dir("lib/features");
    char feature_path[512];
    sprintf(feature_path, "lib/features/%s", feature_name);
    make_dir(feature_path);
    sprintf(feature_path, "lib/features/%s/%s.dart", feature_name, feature_name);
    create_file(feature_path, "export 'data/data.dart';\nexport 'domain/domain.dart';\nexport 'presentation/presentation.dart';\n");

    // --- CREATE LAYERS ---
    if (has_data)
        create_data_layer(feature_name, 0);
    if (has_domain)
        create_domain_layer(feature_name, 0);
    if (has_presentation)
        create_presentation_layer(feature_name, 0, use_bloc);

    // --- TEST MIRROR ---
    if (has_test)
    {
        make_dir("test");
        make_dir("test/features");
        sprintf(feature_path, "test/features/%s", feature_name);
        make_dir(feature_path);
        if (has_data)
            create_data_layer(feature_name, 1);
        if (has_domain)
            create_domain_layer(feature_name, 1);
        if (has_presentation)
            create_presentation_layer(feature_name, 1, use_bloc);

        make_dir("test/helpers");
        create_file("test/helpers/helpers.dart", NULL);
        create_file("test/helpers/mock.dart", NULL);
    }

    // --- SERVICE LOCATOR ---
    create_service_locator(feature_name, use_bloc, has_data, has_domain, has_presentation);

    // --- DEPENDENCIES ---
    if (install_deps)
        install_dependencies();

    // --- BUILD RUNNER ---
    if (run_build && has_presentation)
    {
        printf("\n🔨 Running build_runner for Freezed...\n");
        int ret = system("dart run build_runner build --delete-conflicting-outputs > /dev/null 2>&1");
        if (ret != 0)
            printf("⚠️ build_runner failed. Check your Freezed setup.\n");
        else
            printf("  [ok] build_runner completed successfully.\n");
    }
    else if (run_build && !has_presentation)
    {
        printf("\n⚠️ Skipping build_runner: No presentation layer (Cubit/BLoC) created.\n");
    }

    printf("\n🚀 Feature '%s' ready!\n\n", feature_name);
    return 0;
}