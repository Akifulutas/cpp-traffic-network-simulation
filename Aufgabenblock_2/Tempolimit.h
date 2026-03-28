#pragma once  // Stellt sicher, dass diese Header-Datei nur einmal im Übersetzungsprozess eingebunden wird.

#include <numeric>   // Bibliothek für numerische Operationen (hier nicht direkt benötigt).
#include <limits>    // Bibliothek zur Bestimmung von numerischen Grenzwerten.

// Definition einer Aufzählung (enum class) für verschiedene Tempolimits.
enum class Tempolimit {
    Innerorts = 50,
    Landstrasse = 100,
    Autobahn = std::numeric_limits<int>::max()
};
