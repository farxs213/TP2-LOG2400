
cmake_minimum_required(VERSION 3.15)
project(PolyInfusion LANGUAGES CXX)

add_library(PolyInfusionCore STATIC

    include/commandes/Commande.h
    include/commandes/CommandeSelection.h
    include/commandes/CommandePortions.h
    src/commandes/CommandeSelection.cpp
    src/commandes/CommandePortions.cpp
    include/commandes/HistoriqueCommandes.h
    src/commandes/HistoriqueCommandes.cpp
    include/commandes/CommandeComposite.h
    src/commandes/CommandeComposite.cpp
    include/commandes/CatalogueRoutines.h
    src/commandes/CatalogueRoutines.cpp
    include/commandes/IterateurRoutine.h
    src/commandes/IterateurRoutine.cpp

    include/materiel/SystemeChauffage.h
    include/materiel/DistributeurEau.h
    include/materiel/DistributeurThe.h

    include/materiel/SystemeChauffageCompact.h
    include/materiel/SystemeChauffagePro.h
    src/materiel/SystemeChauffageCompact.cpp
    src/materiel/SystemeChauffagePro.cpp

    include/materiel/DistributeurEauCompact.h
    include/materiel/DistributeurEauPro.h
    src/materiel/DistributeurEauCompact.cpp
    src/materiel/DistributeurEauPro.cpp

    include/materiel/DistributeurTheCompact.h
    include/materiel/DistributeurThePro.h
    src/materiel/DistributeurTheCompact.cpp
    src/materiel/DistributeurThePro.cpp

    include/materiel/Reserves.h
    include/materiel/TypeThe.h
    src/materiel/Reserves.cpp

    include/materiel/ObservateurReserve.h
    include/materiel/NotificationEcran.h
    include/materiel/NotificationDistante.h
    src/materiel/NotificationEcran.cpp
    src/materiel/NotificationDistante.cpp

    include/materiel/FabriqueMachine.h
    include/materiel/FabriqueCompact.h
    include/materiel/FabriquePro.h
    src/materiel/FabriqueCompact.cpp
    src/materiel/FabriquePro.cpp

    include/Profils/ProfilInfusion.h
    include/Profils/ProfilVert.h
    include/Profils/ProfilNoir.h
    include/Profils/ProfilOolong.h

    src/Profils/ProfilInfusion.cpp
    src/Profils/ProfilVert.cpp
    src/Profils/ProfilNoir.cpp
    src/Profils/ProfilOolong.cpp

    include/MachinePolyInfusion.h
    src/MachinePolyInfusion.cpp
)

target_include_directories(PolyInfusionCore PUBLIC include)
target_compile_features(PolyInfusionCore PUBLIC cxx_std_17)

add_executable(PolyInfusion
    src/main.cpp
    include/console/Console.h
    src/console/Console.cpp
)
target_link_libraries(PolyInfusion PRIVATE PolyInfusionCore)

function(configurerCible cible)
    set_target_properties(${cible} PROPERTIES CXX_EXTENSIONS OFF)
    if(MSVC)
        target_compile_options(${cible} PRIVATE /W4 /utf-8)
    else()
        target_compile_options(${cible} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

configurerCible(PolyInfusionCore)
configurerCible(PolyInfusion)

include(CTest)
if(BUILD_TESTING)
    add_executable(TestCommandes tests/TestCommandes.cpp)
    target_link_libraries(TestCommandes PRIVATE PolyInfusionCore)
    configurerCible(TestCommandes)
    add_test(NAME CommandesElementaires COMMAND TestCommandes)

    add_executable(TestHistorique tests/TestHistorique.cpp)
    target_link_libraries(TestHistorique PRIVATE PolyInfusionCore)
    configurerCible(TestHistorique)
    add_test(NAME HistoriqueCommandes COMMAND TestHistorique)

    add_executable(TestComposite tests/TestComposite.cpp)
    target_link_libraries(TestComposite PRIVATE PolyInfusionCore)
    configurerCible(TestComposite)
    add_test(NAME CommandesComposites COMMAND TestComposite)

    add_executable(TestRoutines tests/TestRoutines.cpp)
    target_link_libraries(TestRoutines PRIVATE PolyInfusionCore)
    configurerCible(TestRoutines)
    add_test(NAME CatalogueRoutines COMMAND TestRoutines)

    add_executable(TestIterateur tests/TestIterateur.cpp)
    target_link_libraries(TestIterateur PRIVATE PolyInfusionCore)
    configurerCible(TestIterateur)
    add_test(NAME IterateurRoutine COMMAND TestIterateur)
    add_test(NAME InfusionsEtReserves
        COMMAND "${CMAKE_COMMAND}"
            "-DPROGRAMME=$<TARGET_FILE:PolyInfusion>"
            "-DTRAVAIL=${CMAKE_CURRENT_BINARY_DIR}/tests-infusions"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/TestInfusions.cmake")
    add_test(NAME ScenariosOfficiels1a5
        COMMAND "${CMAKE_COMMAND}"
            "-DPROGRAMME=$<TARGET_FILE:PolyInfusion>"
            "-DTRAVAIL=${CMAKE_CURRENT_BINARY_DIR}/tests-scenarios"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/TestScenarios.cmake")
endif()
