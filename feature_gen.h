#ifndef FEATURE_GEN_H
#define FEATURE_GEN_H

#include "utils.h"

// --- DEPENDENCIES ---

void install_dependencies()
{
    printf("\n📦 Installing/checking dependencies...\n");

    // Comando único para todas las dependencias normales
    int ret = system("flutter pub add bloc flutter_bloc equatable get_it freezed_annotation bloc_test mocktail > /dev/null 2>&1");
    if (ret != 0)
        printf("⚠️ Failed to install one or more main dependencies. Check pubspec.yaml.\n");
    else
        printf("  [ok] Main dependencies are installed.\n");

    // Dev dependencies
    ret = system("flutter pub add dev:build_runner dev:freezed > /dev/null 2>&1");
    if (ret != 0)
        printf("⚠️ Failed to install one or more dev dependencies. Check pubspec.yaml.\n");
    else
        printf("  [ok] Dev dependencies are installed.\n");
}

// --- GENERATION BOILERPLATE ---

void write_entity_content(char *path, char *f, int is_test)
{
    char name_cap[128];
    strcpy(name_cap, f);
    name_cap[0] = toupper(name_cap[0]);

    char content[2048];
    if (is_test)
    {
        sprintf(content,
                "import '../../../../../lib/features/%s/%s.dart';\n"
                "import 'package:mocktail/mocktail.dart';\n\n"
                "class Mock%sEntity extends Mock implements %sEntity {}\n",
                f, f, name_cap, name_cap);
    }
    else
    {

        sprintf(content,
                "import 'package:equatable/equatable.dart';\n\n"
                "class %sEntity extends Equatable {\n"
                "  final int id;\n\n"
                "  const %sEntity({this.id = 0});\n\n"
                "  %sEntity copyWith({int? id}) {\n"
                "    return %sEntity(id: id ?? this.id);\n"
                "  }\n\n"
                "  @override\n"
                "  List<Object?> get props => [id];\n"
                "}\n",
                name_cap, name_cap, name_cap, name_cap);
    }
    create_file(path, content);
}

void write_model_content(char *path, char *f, int is_test)
{
    char name_cap[128];
    strcpy(name_cap, f);
    name_cap[0] = toupper(name_cap[0]);

    char content[2048];
    if (is_test)
    {
        sprintf(content,
                "import '../../../../../lib/features/%s/%s.dart';\n"
                "import 'package:mocktail/mocktail.dart';\n\n"
                "class Mock%sModel extends Mock implements %sModel {}\n",
                f, f, name_cap, name_cap);
    }
    else
    {
        sprintf(content,
                "import '../../%s.dart';\n\n" // Importa el barrel de la feature (auth.dart)
                "class %sModel extends %sEntity {\n"
                "  const %sModel({super.id = 0});\n\n"
                "  factory %sModel.fromJson(Map<String, dynamic> json) {\n"
                "    return %sModel(id: json['id'] as int? ?? 0);\n"
                "  }\n\n"
                "  factory %sModel.fromEntity(%sEntity entity) {\n"
                "    return %sModel(id: entity.id);\n"
                "  }\n\n"
                "  Map<String, dynamic> toJson() => {'id': id};\n"
                "}\n",
                f, name_cap, name_cap, name_cap, name_cap, name_cap, name_cap, name_cap, name_cap);
    }
    create_file(path, content);
}

void write_repository_content(char *path, char *f)
{
    char name_cap[128];
    strcpy(name_cap, f);
    name_cap[0] = toupper(name_cap[0]);

    char content[1024];
    sprintf(content,
            "import '../../%s.dart';\n\n" // Barrel de la feature
            "abstract class %sRepository {\n"
            "  Future<%sEntity> get%sData();\n"
            "}\n",
            f, name_cap, name_cap, name_cap);

    create_file(path, content);
}

void write_repository_impl_content(char *path, char *f, int is_test)
{
    char name_cap[128];
    strcpy(name_cap, f);
    name_cap[0] = toupper(name_cap[0]);

    char content[1024];
    if (is_test)
    {
        sprintf(content,
                "import '../../../../../lib/features/%s/%s.dart';\n"
                "import 'package:mocktail/mocktail.dart';\n\n"
                "class Mock%sRepositoryImpl extends Mock implements %sRepositoryImpl {}\n\n"
                "void main() {}\n",
                f, f, name_cap, name_cap);
    }
    else
    {

        sprintf(content,
                "import '../../%s.dart';\n\n"
                "class %sRepositoryImpl implements %sRepository {\n"
                "  final %sDatasource datasource;\n\n"
                "  %sRepositoryImpl({required this.datasource});\n\n"
                "  @override\n"
                "  Future<%sEntity> get%sData() async {\n"
                "    return await datasource.get%sFromApi();\n"
                "  }\n"
                "}\n",
                f, name_cap, name_cap, name_cap, name_cap, name_cap, name_cap, name_cap);
    }
    create_file(path, content);
}

void write_datasource_content(char *path, char *f, int is_test)
{
    char name_cap[128];
    strcpy(name_cap, f);
    name_cap[0] = toupper(name_cap[0]);

    char content[1024];
    if (is_test)
    {
        sprintf(content,
                "import '../../../../../lib/features/%s/%s.dart';\n"
                "import 'package:mocktail/mocktail.dart';\n\n"
                "class Mock%sDatasource extends Mock implements %sDatasource {}\n",
                f, f, name_cap, name_cap);
    }
    else
    {
        sprintf(content,
                "import '../../%s.dart';\n\n" // Barrel de la feature
                "abstract class %sDatasource {\n"
                "  Future<%sModel> get%sFromApi();\n"
                "}\n"
                "class %sDatasourceImpl implements %sDatasource {\n\n"
                "  @override\n"
                "  Future<%sModel> get%sFromApi() {\n"
                "    throw UnimplementedError();\n"
                "  }\n"
                "}\n",
                f, name_cap, name_cap, name_cap, name_cap, name_cap, name_cap, name_cap);
    }
    create_file(path, content);
}

void write_cubit_content(char *path, char *f, int is_test)
{

    char name_cap[128], path_file[512], content[2048];
    strcpy(name_cap, f);
    name_cap[0] = toupper(name_cap[0]);

    if (is_test)
    {
        sprintf(path_file, "%s/%s_cubit_test.dart", path, f);
        sprintf(content,
                "import '../../../../../../lib/features/%s/%s.dart';\n"
                "import 'package:bloc_test/bloc_test.dart';\n\n"
                "class Mock%sCubit extends MockCubit<%sState> implements %sCubit {}\n\n"
                "void main() {}\n",
                f, f, name_cap, name_cap, name_cap);
        create_file(path_file, content);
    }
    else
    {
        // Producción: STATE con Freezed
        sprintf(path_file, "%s/%s_state.dart", path, f);
        sprintf(content,
                "part of '%s_cubit.dart';\n\n"
                "@freezed\n"
                "sealed class %sState with _$%sState {\n"
                "  const factory %sState.initial() = %sInitialState;\n"
                "  const factory %sState.loading() = %sLoadingState;\n"
                "  const factory %sState.loaded() = %sLoadedState;\n"
                "}\n",
                f, name_cap, name_cap, name_cap, name_cap, name_cap, name_cap, name_cap, name_cap);
        create_file(path_file, content);

        // Producción: CUBIT
        sprintf(path_file, "%s/%s_cubit.dart", path, f);
        sprintf(content,
                "import 'package:flutter_bloc/flutter_bloc.dart';\n"
                "import 'package:freezed_annotation/freezed_annotation.dart';\n"
                "import '../../../%s.dart';\n\n"
                "part '%s_state.dart';\n"
                "part '%s_cubit.freezed.dart';\n\n"
                "class %sCubit extends Cubit<%sState> {\n"
                "  %sCubit({required %sRepository %sRepository}) : super(const %sState.initial());\n"
                "}\n",
                f, f, f, name_cap, name_cap, name_cap, name_cap, f, name_cap);
        create_file(path_file, content);
    }
}

void write_bloc_content(char *path, char *f, int is_test)
{

    char name_cap[128], path_file[512], content[2048];
    strcpy(name_cap, f);
    name_cap[0] = toupper(name_cap[0]);

    if (is_test)
    {
        sprintf(path_file, "%s/%s_bloc_test.dart", path, f);
        sprintf(content,
                "import '../../../../../../lib/features/%s/%s.dart';\n"
                "import 'package:bloc_test/bloc_test.dart';\n\n"
                "class Mock%sBloc extends MockBloc<%sEvent, %sState> implements %sBloc {}\n\n"
                "void main() {}\n",
                f, f, name_cap, name_cap, name_cap, name_cap);
        create_file(path_file, content);
    }
    else
    {

        // 1. EVENT
        sprintf(path_file, "%s/%s_event.dart", path, f);
        sprintf(content,
                "part of '%s_bloc.dart';\n\n"
                "@freezed\n"
                "class %sEvent with _$%sEvent {\n"
                "  const factory %sEvent.started() = %sStartedEvent;\n"
                "}\n",
                f, name_cap, name_cap, name_cap, name_cap);
        create_file(path_file, content);

        // 2. STATE
        sprintf(path_file, "%s/%s_state.dart", path, f);

        sprintf(content,
                "part of '%s_bloc.dart';\n\n"
                "@freezed\n"
                "sealed class %sState with _$%sState {\n"
                "  const factory %sState.initial() = %sInitialState;\n"
                "  const factory %sState.loading() = %sLoadingState;\n"
                " const factory %sState.loaded() = %sLoadedState;\n"
                "}\n",
                f, name_cap, name_cap, name_cap, name_cap, name_cap, name_cap, name_cap, name_cap);
        create_file(path_file, content);

        // 3. BLOC
        sprintf(path_file, "%s/%s_bloc.dart", path, f);

        sprintf(content,
                "import 'package:flutter_bloc/flutter_bloc.dart';\n"
                "import 'package:freezed_annotation/freezed_annotation.dart';\n"
                "import '../../../%s.dart';\n\n"
                "part '%s_event.dart';\n"
                "part '%s_state.dart';\n"
                "part '%s_bloc.freezed.dart';\n\n"
                "class %sBloc extends Bloc<%sEvent, %sState> {\n"
                "  %sBloc({required %sRepository %sRepository}) : super(const %sState.initial()) {\n"
                "    on<%sStartedEvent>((event, emit) {\n"
                "      // logic\n"
                "    });\n"
                "  }\n"
                "}\n",
                f, f, f, f, name_cap, name_cap, name_cap, name_cap, name_cap, f, name_cap, name_cap);
        create_file(path_file, content);
    }
}

void register_feature_in_locator(char *f, int use_bloc, int has_data, int has_domain, int has_presentation)
{
    char path[] = "lib/core/services/locator/locator_service.dart";
    char import_line[512];
    char registry_guide[2048];
    char name_cap[128];

    strcpy(name_cap, f);
    name_cap[0] = toupper(name_cap[0]);
    char *type = use_bloc ? "Bloc" : "Cubit";

    sprintf(import_line, "import '../../../features/%s/%s.dart';\n", f, f);

    // Empezamos a construir el comentario de la guía
    sprintf(registry_guide, "\n/* [%s FEATURE REGISTRY]\n", name_cap);

    // Solo Factory si hay presentación y dominio (para inyectar el Repo)
    if (has_presentation)
    {
        char factory_line[256];
        sprintf(factory_line, "  sl.registerFactory(() => %s%s(sl<%sRepository>()));\n\n", name_cap, type, name_cap);
        strcat(registry_guide, factory_line);
    }

    // Solo DataSources si hay capa de datos
    if (has_data)
    {
        char data_line[256];
        sprintf(data_line, "  sl.registerLazySingleton<%sDatasource>(\n    () => %sDatasourceImpl(),\n  );\n\n", name_cap, name_cap);
        strcat(registry_guide, data_line);
    }

    // Solo Repository si hay datos y dominio
    if (has_data && has_domain)
    {
        char repo_line[512];
        sprintf(repo_line, "  sl.registerLazySingleton<%sRepository>(\n    () => %sRepositoryImpl(datasource: sl<%sDatasource>()),\n  );\n", name_cap, name_cap, name_cap);
        strcat(registry_guide, repo_line);
    }

    strcat(registry_guide, "*/\n");

    // --- Lógica de lectura y escritura (se mantiene igual) ---
    FILE *file = fopen(path, "r");
    if (!file)
        return;

    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);

    char *old_content = malloc(size + 1);
    fread(old_content, 1, size, file);
    old_content[size] = '\0';
    fclose(file);

    if (strstr(old_content, f) == NULL)
    {
        FILE *file_write = fopen(path, "w");
        if (file_write)
        {
            fprintf(file_write, "%s%s%s", import_line, old_content, registry_guide);
            fclose(file_write);
            printf("  [UPDATED] %s (Custom registry guide added)\n", path);
        }
    }
    free(old_content);
}

// --- GENERATION LAYERS ---

void create_data_layer(char *f, int is_test)
{
    char path[512], c[1024], base[256];
    sprintf(base, "%s/features/%s/data", is_test ? "test" : "lib", f);

    make_dir(base);
    sprintf(path, "%s/datasources", base);
    make_dir(path);
    sprintf(path, "%s/models", base);
    make_dir(path);
    sprintf(path, "%s/repositories", base);
    make_dir(path);

    sprintf(path, "%s/data.dart", base);
    create_file(path, "export 'datasources/datasources.dart';\nexport 'models/models.dart';\nexport 'repositories/repositories.dart';\n");

    sprintf(path, "%s/datasources/datasources.dart", base);
    sprintf(c, "export '%s_datasource%s.dart';\n", f, is_test ? "_mock" : "");
    create_file(path, c);

    sprintf(path, "%s/models/models.dart", base);
    sprintf(c, "export '%s_model.dart';\n", f);
    create_file(path, c);

    sprintf(path, "%s/repositories/repositories.dart", base);
    sprintf(c, "export '%s_repository_impl%s.dart';\n", f, is_test ? "_test" : "");
    create_file(path, c);

    sprintf(path, "%s/datasources/%s_datasource%s.dart", base, f, is_test ? "_mock" : "");
    write_datasource_content(path, f, is_test);
    sprintf(path, "%s/models/%s_model.dart", base, f);
    write_model_content(path, f, is_test);
    sprintf(path, "%s/repositories/%s_repository_impl%s.dart", base, f, is_test ? "_test" : "");
    write_repository_impl_content(path, f, is_test);
}

void create_domain_layer(char *f, int is_test)
{
    char path[512], c[1024], base[256];
    sprintf(base, "%s/features/%s/domain", is_test ? "test" : "lib", f);

    make_dir(base);
    sprintf(path, "%s/entities", base);
    make_dir(path);
    sprintf(path, "%s/repositories", base);
    make_dir(path);
    sprintf(path, "%s/usecases", base);
    make_dir(path);
    if (!is_test)
    {
        sprintf(path, "%s/usecases", base);
        make_dir(path);
    }

    sprintf(path, "%s/domain.dart", base);
    sprintf(c, "export 'entities/entities.dart';\nexport 'repositories/repositories.dart';\n%s", is_test ? "" : "export 'usecases/usecases.dart';\n");
    create_file(path, c);

    sprintf(path, "%s/entities/entities.dart", base);
    sprintf(c, "export '%s_entity.dart';\n", f);
    create_file(path, c);

    sprintf(path, "%s/repositories/repositories.dart", base);
    sprintf(c, "export '%s_repository.dart';\n", f);
    create_file(path, is_test ? NULL : c);

    sprintf(path, "%s/usecases/usecases.dart", base);
    create_file(path, NULL);

    sprintf(path, "%s/entities/%s_entity.dart", base, f);
    write_entity_content(path, f, is_test);
    if (!is_test)
    {
        sprintf(path, "%s/repositories/%s_repository.dart", base, f);
        write_repository_content(path, f);
    }
}

void create_presentation_layer(char *f, int is_test, int use_bloc)
{
    char path[512], content[1024], base[256], folder_logic[512];
    char *type_folder = use_bloc ? "blocs" : "cubits";
    char *type_suffix = use_bloc ? "bloc" : "cubit";

    sprintf(base, "%s/features/%s/presentation", is_test ? "test" : "lib", f);
    make_dir(base);

    sprintf(path, "%s/%s", base, type_folder);
    make_dir(path);
    sprintf(path, "%s/pages", base);
    make_dir(path);
    sprintf(path, "%s/widgets", base);
    make_dir(path);

    sprintf(folder_logic, "%s/%s/%s_%s", base, type_folder, f, type_suffix);
    make_dir(folder_logic);

    sprintf(path, "%s/presentation.dart", base);
    sprintf(content, "export '%s/%s.dart';\nexport 'pages/pages.dart';\nexport 'widgets/widgets.dart';\n", type_folder, type_folder);
    create_file(path, content);

    sprintf(path, "%s/%s/%s.dart", base, type_folder, type_folder);
    sprintf(content, "export '%s_%s/%s_%s%s.dart';\n", f, type_suffix, f, type_suffix, is_test ? "_test" : "");
    create_file(path, content);

    char *suffix = is_test ? "_test" : "";

    sprintf(path, "%s/pages/pages.dart", base);
    sprintf(content, "export '%s_page%s.dart';\n", f, suffix);
    create_file(path, content);

    sprintf(path, "%s/pages/%s_page%s.dart", base, f, suffix);
    create_file(path, NULL); // Archivo vacío inicial

    sprintf(path, "%s/widgets/widgets.dart", base);
    create_file(path, NULL);

    if (use_bloc)
        write_bloc_content(folder_logic, f, is_test);
    else
        write_cubit_content(folder_logic, f, is_test);
}

void create_service_locator(char *f, int use_bloc, int has_data, int has_domain, int has_presentation)
{
    char path[512], base[256];

    sprintf(base, "lib/core");
    make_dir(base);

    sprintf(path, "%s/core.dart", base);
    append_to_file(path, "export 'services/services.dart';\n");

    sprintf(path, "%s/services", base);
    make_dir(path);

    sprintf(path, "lib/core/services/services.dart");
    append_to_file(path, "export 'locator/locator_service.dart';\n");

    sprintf(path, "lib/core/services/locator");
    make_dir(path);

    sprintf(path, "lib/core/services/locator/locator_service.dart");

    // Si no existe, creamos el boilerplate mínimo
    FILE *check = fopen(path, "r");
    if (!check)
    {
        char *initial_content =
            "import 'package:get_it/get_it.dart';\n\n"
            "final sl = GetIt.instance;\n\n"
            "Future<void> setupLocator() async {\n"
            "  // Register your features here\n"
            "  await sl.allReady();"
            "}\n";
        create_file(path, initial_content);
    }
    else
    {
        fclose(check);
    }

    // Añadimos la información de la nueva feature
    register_feature_in_locator(f, use_bloc, has_data, has_domain, has_presentation);
}

#endif