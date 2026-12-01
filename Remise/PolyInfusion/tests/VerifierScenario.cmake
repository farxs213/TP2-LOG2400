function(verifier nom modele commandes attendu)
    set(entree "${TRAVAIL}/${nom}.txt")
    file(WRITE "${entree}" "${commandes}")
    execute_process(
        COMMAND "${PROGRAMME}" "${modele}"
        INPUT_FILE "${entree}"
        OUTPUT_VARIABLE sortie
        ERROR_VARIABLE erreur
        RESULT_VARIABLE resultat
        TIMEOUT 15
        ENCODING UTF-8
    )
    string(REPLACE "\r\n" "\n" sortie "${sortie}")
    if(NOT "${resultat}" STREQUAL "0" OR NOT "${erreur}" STREQUAL "")
        message(FATAL_ERROR "${nom}: execution echouee (${resultat})\n${erreur}\n${sortie}")
    endif()
    if(NOT "${sortie}" STREQUAL "${attendu}")
        message(FATAL_ERROR "${nom}: sortie differente.\n--- ATTENDU ---\n${attendu}\n--- OBTENU ---\n${sortie}")
    endif()
endfunction()

file(MAKE_DIRECTORY "${TRAVAIL}")

