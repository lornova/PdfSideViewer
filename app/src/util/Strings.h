#pragma once

#include "framework.h"

// Every user-visible UI string in every supported language. The X-list keeps an
// id and all of its translations on one row, so the enum and the per-language
// tables cannot drift apart when entries are added or reordered. Engine-level
// error strings (engine/Document.cpp) stay English: they are produced on the
// worker thread and cached inside result structs, so they cannot follow a
// live language switch anyway.
//
// Mnemonics (&) are chosen unique within each popup (File / View / Sync / Help
// and the rebar context menu) per language; accelerator key names follow the
// local Windows convention (DE Strg/Umschalt, FR Maj), like the Italian
// column's "Ctrl+Più". Ukrainian and Greek mnemonics are Cyrillic/Greek
// letters (the Windows convention for localized software); their modifier key
// names stay Latin (Ctrl/Shift/Alt), only Plus/Minus localize
// (Плюс/Мінус, Συν/Πλην, ES Más/Menos, NL Plus/Min).
//
// X(id, english, italian, german, french, hungarian, ukrainian, romanian,
//   portuguese, greek, spanish, polish, dutch, czech, swedish) - English is
//   British English (en-GB: synchronised); Portuguese is European Portuguese
//   (pt-PT: Ficheiro/Ecrã); Spanish is European Spanish (es-ES: Aceptar);
//   Czech keeps the classic Windows "Storno" for Cancel.
#define PSV_STRING_LIST(X)                                                                         \
    /* menu bar */                                                                                 \
    X(MenuFile, L"&File", L"&File", L"&Datei", L"&Fichier", L"&Fájl", L"&Файл", L"&Fișier",        \
      L"&Ficheiro", L"&Αρχείο", L"&Archivo", L"&Plik", L"&Bestand", L"&Soubor", L"&Arkiv")         \
    /* Mnemonics: N is already taken in the File popup by half these languages                     \
       (Ce&ntre, &Nedávné soubory), so each one uses the first letter of "new                      \
       window" that its own File entries left free */                                              \
    X(MenuNewWindow, L"Ne&w Window\tCtrl+N", L"Nuova &finestra\tCtrl+N",                           \
      L"&Neues Fenster\tStrg+N", L"&Nouvelle fenêtre\tCtrl+N", L"Új &ablak\tCtrl+N",               \
      L"&Нове вікно\tCtrl+N", L"&Fereastră nouă\tCtrl+N", L"Nova &janela\tCtrl+N",                 \
      L"Νέο πα&ράθυρο\tCtrl+N", L"N&ueva ventana\tCtrl+N", L"No&we okno\tCtrl+N",                  \
      L"&Nieuw venster\tCtrl+N", L"Nové &okno\tCtrl+N", L"&Nytt fönster\tCtrl+N")                  \
    X(NewWindowFailed, L"Could not open a new window",                                             \
      L"Impossibile aprire una nuova finestra",                                                    \
      L"Neues Fenster konnte nicht geöffnet werden",                                               \
      L"Impossible d'ouvrir une nouvelle fenêtre", L"Nem sikerült új ablakot nyitni",              \
      L"Не вдалося відкрити нове вікно", L"Nu s-a putut deschide o fereastră nouă",                \
      L"Não foi possível abrir uma nova janela",                                                   \
      L"Δεν ήταν δυνατό το άνοιγμα νέου παραθύρου", L"No se pudo abrir una ventana nueva",         \
      L"Nie można otworzyć nowego okna", L"Kan geen nieuw venster openen",                         \
      L"Nepodařilo se otevřít nové okno", L"Det gick inte att öppna ett nytt fönster")             \
    X(MenuOpenLeft, L"Open &Left...\tCtrl+O", L"Apri a &sinistra...\tCtrl+O",                      \
      L"&Links öffnen...\tStrg+O", L"Ouvrir à &gauche...\tCtrl+O",                                 \
      L"Megnyitás &balra...\tCtrl+O", L"Відкрити &ліворуч...\tCtrl+O",                             \
      L"Deschide la &stânga...\tCtrl+O", L"Abrir à &esquerda...\tCtrl+O",                          \
      L"Άνοιγμα &αριστερά...\tCtrl+O", L"Abrir a la &izquierda...\tCtrl+O",                        \
      L"Otwórz po &lewej...\tCtrl+O", L"&Links openen...\tCtrl+O",                                 \
      L"Otevřít v&levo...\tCtrl+O", L"Öppna till &vänster...\tCtrl+O")                             \
    X(MenuOpenRight, L"Open &Right...\tCtrl+Shift+O", L"Apri a &destra...\tCtrl+Shift+O",          \
      L"&Rechts öffnen...\tStrg+Umschalt+O", L"Ouvrir à &droite...\tCtrl+Maj+O",                   \
      L"Megnyitás &jobbra...\tCtrl+Shift+O", L"Відкрити &праворуч...\tCtrl+Shift+O",               \
      L"Deschide la &dreapta...\tCtrl+Shift+O", L"Abrir à &direita...\tCtrl+Shift+O",              \
      L"Άνοιγμα &δεξιά...\tCtrl+Shift+O", L"Abrir a la &derecha...\tCtrl+Shift+O",                 \
      L"Otwórz po &prawej...\tCtrl+Shift+O", L"&Rechts openen...\tCtrl+Shift+O",                   \
      L"Otevřít v&pravo...\tCtrl+Shift+O", L"Öppna till &höger...\tCtrl+Shift+O")                  \
    X(MenuOpenCenter, L"Open Ce&ntre...\tCtrl+Shift+M", L"Apri al ce&ntro...\tCtrl+Shift+M",       \
      L"&Mitte öffnen...\tStrg+Umschalt+M", L"Ouvrir au &centre...\tCtrl+Maj+M",                   \
      L"Meg&nyitás középre...\tCtrl+Shift+M", L"Відкрити по &центру...\tCtrl+Shift+M",             \
      L"Deschide la ce&ntru...\tCtrl+Shift+M", L"Abrir ao ce&ntro...\tCtrl+Shift+M",               \
      L"Άνοιγμα στο κέ&ντρο...\tCtrl+Shift+M", L"Abrir en el ce&ntro...\tCtrl+Shift+M",            \
      L"Otwórz &na środku...\tCtrl+Shift+M", L"In het &midden openen...\tCtrl+Shift+M",            \
      L"Otevřít &uprostřed...\tCtrl+Shift+M", L"Öppna i &mitten...\tCtrl+Shift+M")                 \
    X(MenuCloseDoc, L"&Close\tCtrl+W", L"C&hiudi\tCtrl+W", L"S&chließen\tStrg+W",                  \
      L"&Fermer\tCtrl+W", L"Be&zárás\tCtrl+W", L"&Закрити\tCtrl+W", L"În&chide\tCtrl+W",           \
      L"Fe&char\tCtrl+W", L"&Κλείσιμο\tCtrl+W", L"&Cerrar\tCtrl+W", L"&Zamknij\tCtrl+W",           \
      L"&Sluiten\tCtrl+W", L"&Zavřít\tCtrl+W", L"&Stäng\tCtrl+W")                                  \
    X(MenuCloseSession, L"Close &Session", L"Ch&iudi sessione", L"&Sitzung schließen",             \
      L"Fermer la &session", L"&Munkamenet bezárása", L"Закрити &сеанс",                           \
      L"Închide s&esiunea", L"&Fechar sessão", L"Κλείσιμο &συνεδρίας", L"Cerrar s&esión",          \
      L"Zamknij &sesję", L"S&essie sluiten", L"Zavřít &relaci", L"Stäng s&ession")                 \
    X(MenuRecentFiles, L"Recent &Files", L"File recen&ti", L"&Zuletzt verwendete Dateien",         \
      L"Fichiers &récents", L"&Legutóbbi fájlok", L"Останні &файли", L"Fișiere &recente",          \
      L"Ficheiros &recentes", L"Πρόσφατα αρ&χεία", L"Archivos &recientes",                         \
      L"Ostatnie plik&i", L"Recente &bestanden", L"&Nedávné soubory", L"Senaste &filer")           \
    /* the list now holds two- AND three-document arrangements, hence                              \
       "sessions" rather than "pairs" (same wording as Close Session) */                           \
    X(MenuRecentSessions, L"Recent Sess&ions", L"Sessioni re&centi",                               \
      L"Le&tzte Sitzungen", L"Sess&ions récentes", L"Legutóbbi m&unkamenetek",                     \
      L"Ос&танні сеанси", L"Sesi&uni recente", L"Sessões recen&tes",                               \
      L"&Πρόσφατες συνεδρίες", L"Sesiones recien&tes", L"Os&tatnie sesje",                         \
      L"Recen&te sessies", L"Nedávné rela&ce", L"Senaste sess&ioner")                              \
    X(MenuMruEmpty, L"(empty)", L"(vuoto)", L"(leer)", L"(vide)", L"(üres)", L"(порожньо)",        \
      L"(gol)", L"(vazio)", L"(κενό)", L"(vacío)", L"(pusto)", L"(leeg)", L"(prázdné)",            \
      L"(tomt)")                                                                                   \
    X(MruMissingFile, L"File not found:\n", L"File non trovato:\n",                                \
      L"Datei nicht gefunden:\n", L"Fichier introuvable :\n", L"A fájl nem található:\n",          \
      L"Файл не знайдено:\n", L"Fișierul nu a fost găsit:\n",                                      \
      L"Ficheiro não encontrado:\n", L"Το αρχείο δεν βρέθηκε:\n",                                  \
      L"Archivo no encontrado:\n", L"Nie znaleziono pliku:\n",                                     \
      L"Bestand niet gevonden:\n", L"Soubor nenalezen:\n", L"Filen hittades inte:\n")              \
    X(MenuOptions, L"&Options...", L"&Opzioni...", L"&Optionen...", L"&Options...",                \
      L"Beállí&tások...", L"П&араметри...", L"&Opțiuni...", L"&Opções...",                         \
      L"&Επιλογές...", L"&Opciones...", L"&Opcje...", L"&Opties...", L"&Možnosti...",              \
      L"Al&ternativ...")                                                                           \
    X(MenuExit, L"E&xit\tAlt+F4", L"&Esci\tAlt+F4", L"&Beenden\tAlt+F4", L"&Quitter\tAlt+F4",      \
      L"&Kilépés\tAlt+F4", L"Ви&йти\tAlt+F4", L"&Ieșire\tAlt+F4", L"&Sair\tAlt+F4",                \
      L"Έ&ξοδος\tAlt+F4", L"&Salir\tAlt+F4", L"Za&kończ\tAlt+F4", L"&Afsluiten\tAlt+F4",           \
      L"&Konec\tAlt+F4", L"&Avsluta\tAlt+F4")                                                      \
    /* Edit menu. The top-level mnemonic is free of File/View/Sync/Help in EVERY */                \
    /* language: FR cannot take E (Aid&e), HU cannot take S (&Szinkronizálás), */                  \
    /* NL cannot take B nor E (&Bestand, B&eeld). */                                               \
    X(MenuEdit, L"&Edit", L"&Modifica", L"&Bearbeiten", L"Éditio&n", L"Szerkesz&tés",              \
      L"&Редагування", L"&Editare", L"&Editar", L"&Επεξεργασία", L"&Edición", L"&Edycja",          \
      L"Be&werken", L"Ú&pravy", L"&Redigera")                                                      \
    X(MenuCopy, L"&Copy\tCtrl+C", L"&Copia\tCtrl+C", L"&Kopieren\tStrg+C", L"&Copier\tCtrl+C",     \
      L"&Másolás\tCtrl+C", L"&Копіювати\tCtrl+C", L"Copia&ză\tCtrl+C", L"&Copiar\tCtrl+C",         \
      L"&Αντιγραφή\tCtrl+C", L"&Copiar\tCtrl+C", L"&Kopiuj\tCtrl+C", L"&Kopiëren\tCtrl+C",         \
      L"&Kopírovat\tCtrl+C", L"&Kopiera\tCtrl+C")                                                  \
    X(MenuFind, L"&Find...\tCtrl+F", L"&Trova...\tCtrl+F", L"&Suchen...\tStrg+F",                  \
      L"&Rechercher...\tCtrl+F", L"&Keresés...\tCtrl+F", L"&Знайти...\tCtrl+F",                    \
      L"&Caută...\tCtrl+F", L"&Localizar...\tCtrl+F", L"&Εύρεση...\tCtrl+F",                       \
      L"&Buscar...\tCtrl+F", L"&Znajdź...\tCtrl+F", L"&Zoeken...\tCtrl+F",                         \
      L"&Najít...\tCtrl+F", L"&Sök...\tCtrl+F")                                                    \
    X(MenuFindNext, L"Find &Next\tF3", L"Trova &successivo\tF3", L"&Weitersuchen\tF3",             \
      L"Rechercher le &suivant\tF3", L"Kö&vetkező találat\tF3", L"Знайти &далі\tF3",               \
      L"Caută &următorul\tF3", L"Localizar &seguinte\tF3", L"Εύρεση ε&πόμενου\tF3",                \
      L"Buscar &siguiente\tF3", L"Znajdź &następny\tF3", L"&Volgende zoeken\tF3",                  \
      L"Najít &další\tF3", L"Sök &nästa\tF3")                                                      \
    X(MenuFindPrev, L"Find &Previous\tShift+F3", L"Trova &precedente\tShift+F3",                   \
      L"&Rückwärts suchen\tUmschalt+F3", L"Rechercher le &précédent\tMaj+F3",                      \
      L"&Előző találat\tShift+F3", L"Знайти &назад\tShift+F3",                                     \
      L"Caută &anteriorul\tShift+F3", L"Localizar &anterior\tShift+F3",                            \
      L"Εύρεση προη&γούμενου\tShift+F3", L"Buscar &anterior\tShift+F3",                            \
      L"Znajdź &poprzedni\tShift+F3", L"V&orige zoeken\tShift+F3",                                 \
      L"Najít &předchozí\tShift+F3", L"Sök &föregående\tShift+F3")                                 \
    X(MenuMatchCase, L"Match Cas&e", L"&Maiuscole/minuscole",                                      \
      L"&Groß-/Kleinschreibung beachten", L"Respecter la cass&e",                                  \
      L"Kis- és nagybe&tű megkülönböztetése", L"&Враховувати регістр",                             \
      L"Ține cont de &majuscule și minuscule", L"&Diferenciar maiúsculas de minúsculas",           \
      L"&Διάκριση πεζών/κεφαλαίων", L"Coincidir &mayúsculas y minúsculas",                         \
      L"&Uwzględnij wielkość liter", L"&Hoofdlettergevoelig",                                      \
      L"&Rozlišovat malá a velká písmena", L"Matcha skift&läge")                                   \
    X(MenuWholeWord, L"Match &Whole Word", L"Parola &intera", L"Nur ganzes W&ort suchen",          \
      L"&Mot entier", L"&Csak teljes szó", L"&Лише слово цілком", L"Numai cuvinte &întregi",       \
      L"Apenas palavras &inteiras", L"&Μόνο ολόκληρες λέξεις", L"Solo palabras comple&tas",        \
      L"Tylko &całe wyrazy", L"Volledi&g woord", L"Pouze &celá slova", L"Matcha &hela ord")        \
    X(MenuRegex, L"Use &Regular Expression", L"Espressione &regolare", L"Regulärer &Ausdruck",     \
      L"E&xpression régulière", L"Reguláris kife&jezés", L"&Регулярний вираз",                     \
      L"Expresie re&gulată", L"Expressão re&gular", L"Κανονική έκ&φραση",                          \
      L"Expresión re&gular", L"Wyrażenie re&gularne", L"&Reguliere expressie",                     \
      L"Regulární &výraz", L"Reguljärt &uttryck")                                                  \
    X(MenuView, L"&View", L"&Visualizza", L"&Ansicht", L"&Affichage", L"&Nézet", L"&Вигляд",       \
      L"&Vizualizare", L"&Ver", L"&Προβολή", L"&Ver", L"&Widok", L"B&eeld", L"&Zobrazit",          \
      L"&Visa")                                                                                    \
    X(MenuToolbar, L"&Toolbar", L"Barra degli &strumenti", L"&Symbolleiste",                       \
      L"Barre d'&outils", L"&Eszköztár", L"Панель &інструментів", L"Bară de &instrumente",         \
      L"Barra de &ferramentas", L"Γραμμή εργα&λείων", L"Barra de &herramientas",                   \
      L"Pasek &narzędzi", L"&Werkbalk", L"Panel &nástrojů", L"&Verktygsfält")                      \
    X(MenuStatusBar, L"&Status Bar", L"Barra di s&tato", L"S&tatusleiste", L"Barre d'é&tat",       \
      L"Á&llapotsor", L"Рядок с&тану", L"Bară de s&tare", L"Barra de es&tado",                     \
      L"Γραμμή κατά&στασης", L"Barra de es&tado", L"Pasek s&tanu", L"&Statusbalk",                 \
      L"S&tavový řádek", L"&Statusfält")                                                           \
    X(MenuOutline, L"&Outline\tF9", L"Se&gnalibri\tF9", L"&Lesezeichen\tF9", L"&Signets\tF9",      \
      L"&Könyvjelzők\tF9", L"&Закладки\tF9", L"&Marcaje\tF9", L"&Marcadores\tF9",                  \
      L"Σελιδο&δείκτες\tF9", L"&Marcadores\tF9", L"&Zakładki\tF9", L"&Bladwijzers\tF9",            \
      L"&Záložky\tF9", L"&Bokmärken\tF9")                                                          \
    X(MenuLockToolbars, L"Loc&k the Toolbars", L"&Blocca le barre degli strumenti",                \
      L"Symbolleisten &fixieren", L"&Verrouiller les barres d'outils",                             \
      L"Eszköztárak &zárolása", L"Заблок&увати панелі інструментів",                               \
      L"&Blochează barele de instrumente", L"&Bloquear as barras de ferramentas",                  \
      L"Κλείδ&ωμα γραμμών εργαλείων", L"&Bloquear las barras de herramientas",                     \
      L"Za&blokuj paski narzędzi", L"Werkbalken ver&grendelen",                                    \
      L"Zamknout panely nástro&jů", L"&Lås verktygsfälten")                                        \
    /* mnemonics chosen free in BOTH menus that show it (View popup and the                        \
       rebar context menu); pt/es use "esquema" because no free letter of                          \
       either menu occurs in the plainer wording */                                                \
    X(MenuResetToolbarLayout, L"&Reset the Toolbar Layout",                                        \
      L"Ripristina la disposi&zione delle barre degli strumenti",                                  \
      L"&Anordnung der Symbolleisten zurücksetzen",                                                \
      L"Réinitialiser la disposition des &barres d'outils",                                        \
      L"Eszköztár-elrendezés &visszaállítása",                                                     \
      L"&Скинути розташування панелей інструментів",                                               \
      L"Resetează disp&unerea barelor de instrumente",                                             \
      L"Repor o es&quema das barras de ferramentas",                                               \
      L"Επαναφο&ρά διάταξης γραμμών εργαλείων",                                                    \
      L"Restablecer el es&quema de las barras de herramientas",                                    \
      L"Przywróć &układ pasków narzędzi", L"Werkba&lkindeling herstellen",                         \
      L"Obnovit &rozložení panelů nástrojů", L"Å&terställ verktygsfältens layout")                 \
    /* flat radio pair in the View popup (the "Panes" submenu is gone).                            \
       Mnemonics re-picked to stay unique there in every language; pt and nl                       \
       had no two free letters covering these words, so MenuZoomOut (pt:                           \
       Red&uzir) and MenuScrollPaged (nl: &Pagina per pagina) ceded r and n */                     \
    X(MenuPanesTwo, L"Two Pa&nes", L"&Due pannelli", L"Zwei Berei&che", L"&Deux panneaux",         \
      L"Két &panel", L"&Дві панелі", L"&Două panouri", L"Doi&s painéis", L"Δύο πλαίσ&ια",          \
      L"Dos pane&les", L"D&wa panele", L"Twee deelve&nsters", L"&Dva panely", L"Två pa&neler")     \
    X(MenuPanesThree, L"T&hree Panes", L"Tre p&annelli", L"&Drei Bereiche", L"Trois pann&eaux",    \
      L"&Három panel", L"Т&ри панелі", L"Trei pa&nouri", L"T&rês painéis", L"&Τρία πλαίσια",       \
      L"Tre&s paneles", L"Trzy pane&le", L"Dri&e deelvensters", L"Tř&i panely", L"Tr&e paneler")   \
    X(MenuZoomIn, L"Zoom &In\tCtrl+Plus", L"&Ingrandisci\tCtrl+Più",                               \
      L"Ver&größern\tStrg+Plus", L"&Zoom avant\tCtrl+Plus", L"&Nagyítás\tCtrl+Plusz",              \
      L"З&більшити\tCtrl+Плюс", L"Mărir&e\tCtrl+Plus", L"&Ampliar\tCtrl+Mais",                     \
      L"&Μεγέθυνση\tCtrl+Συν", L"&Ampliar\tCtrl+Más", L"&Powiększ\tCtrl+Plus",                     \
      L"&Inzoomen\tCtrl+Plus", L"&Přiblížit\tCtrl+Plus", L"Zooma &in\tCtrl+Plus")                  \
    /* pt mnemonic on the u, not the natural R: r is MenuPanesThree's (the                         \
       only free letter of "Três painéis" once MenuPanesTwo takes the s) */                        \
    X(MenuZoomOut, L"Zoom O&ut\tCtrl+Minus", L"&Riduci\tCtrl+Meno",                                \
      L"Ver&kleinern\tStrg+Minus", L"Zoom arr&ière\tCtrl+Moins",                                   \
      L"K&icsinyítés\tCtrl+Mínusz", L"З&меншити\tCtrl+Мінус", L"Mi&cșorare\tCtrl+Minus",           \
      L"Red&uzir\tCtrl+Menos", L"Σμίκρ&υνση\tCtrl+Πλην", L"&Reducir\tCtrl+Menos",                  \
      L"Po&mniejsz\tCtrl+Minus", L"&Uitzoomen\tCtrl+Min", L"&Oddálit\tCtrl+Minus",                 \
      L"Zooma &ut\tCtrl+Minus")                                                                    \
    X(MenuActualSize, L"&Actual Size\tCtrl+0", L"Dimensioni &effettive\tCtrl+0",                   \
      L"&Originalgröße\tStrg+0", L"Taille &réelle\tCtrl+0", L"&Tényleges méret\tCtrl+0",           \
      L"&Фактичний розмір\tCtrl+0", L"Dimensiune &reală\tCtrl+0", L"Tamanho r&eal\tCtrl+0",        \
      L"Πραγματικό μέγε&θος\tCtrl+0", L"Tamaño r&eal\tCtrl+0",                                     \
      L"&Rzeczywisty rozmiar\tCtrl+0", L"Werkelijke gr&ootte\tCtrl+0",                             \
      L"Sk&utečná velikost\tCtrl+0", L"Ver&klig storlek\tCtrl+0")                                  \
    X(MenuFitWidth, L"Fit &Width\tCtrl+2", L"Adatta &larghezza\tCtrl+2",                           \
      L"An &Breite anpassen\tStrg+2", L"Ajuster à la &largeur\tCtrl+2",                            \
      L"Igazítás &szélességhez\tCtrl+2", L"За &шириною\tCtrl+2",                                   \
      L"Potri&vire la lățime\tCtrl+2", L"Ajustar à &largura\tCtrl+2",                              \
      L"Προσαρμογή στο &πλάτος\tCtrl+2", L"Ajustar al a&ncho\tCtrl+2",                             \
      L"Dopasuj do &szerokości\tCtrl+2", L"Aanpassen aan bree&dte\tCtrl+2",                        \
      L"Přizpůsobit &šířce\tCtrl+2", L"Anpassa till b&redd\tCtrl+2")                               \
    X(MenuFitPage, L"Fit &Page\tCtrl+3", L"Adatta &pagina\tCtrl+3",                                \
      L"An S&eite anpassen\tStrg+3", L"Ajuster à la &page\tCtrl+3",                                \
      L"Igazítás &oldalhoz\tCtrl+3", L"&Ціла сторінка\tCtrl+3",                                    \
      L"&Potrivire la pagină\tCtrl+3", L"Ajustar à &página\tCtrl+3",                               \
      L"Προσαρμογή στη σ&ελίδα\tCtrl+3", L"Ajustar a la &página\tCtrl+3",                          \
      L"Dopasuj do stron&y\tCtrl+3", L"Aanpassen aan p&agina\tCtrl+3",                             \
      L"Přizpůsobit &stránce\tCtrl+3", L"Anpassa till si&da\tCtrl+3")                              \
    X(MenuScrollContinuous, L"&Continuous Scrolling\tCtrl+4", L"Scorrimento c&ontinuo\tCtrl+4",    \
      L"Fortlaufender B&ildlauf\tStrg+4", L"Défilement &continu\tCtrl+4",                          \
      L"&Folyamatos görgetés\tCtrl+4", L"Безперервне про&кручування\tCtrl+4",                      \
      L"Derulare c&ontinuă\tCtrl+4", L"Deslocamento c&ontínuo\tCtrl+4",                            \
      L"Συνε&χής κύλιση\tCtrl+4", L"Desplazamiento c&ontinuo\tCtrl+4",                             \
      L"Przewijanie &ciągłe\tCtrl+4", L"Doorlopend s&crollen\tCtrl+4",                             \
      L"Pl&ynulé posouvání\tCtrl+4", L"Kontinuerlig rullnin&g\tCtrl+4")                            \
    /* nl mnemonic on the P: n is MenuPanesTwo's ("deelvensters" offers no                         \
       other letter the View popup still has free) */                                              \
    X(MenuScrollPaged, L"Page-&by-Page\tCtrl+5", L"Pagina per pagi&na\tCtrl+5",                    \
      L"Seiten&weise\tStrg+5", L"Page par pa&ge\tCtrl+5",                                          \
      L"Oldalankénti gö&rgetés\tCtrl+5", L"&Посторінково\tCtrl+5",                                 \
      L"Pa&gină cu pagină\tCtrl+5", L"Página a pá&gina\tCtrl+5",                                   \
      L"Σελίδα-σελίδ&α\tCtrl+5", L"Pá&gina a página\tCtrl+5",                                      \
      L"Strona po stron&ie\tCtrl+5", L"&Pagina per pagina\tCtrl+5",                                \
      L"Str&ánka po stránce\tCtrl+5", L"Sida &för sida\tCtrl+5")                                   \
    X(MenuGotoPage, L"&Go to Page...\tCtrl+G", L"&Vai alla pagina...\tCtrl+G",                     \
      L"Gehe &zu Seite...\tStrg+G", L"&Aller à la page...\tCtrl+G",                                \
      L"&Ugrás oldalra...\tCtrl+G", L"Пере&йти до сторінки...\tCtrl+G",                            \
      L"&Salt la pagină...\tCtrl+G", L"&Ir para a página...\tCtrl+G",                              \
      L"Μετά&βαση σε σελίδα...\tCtrl+G", L"&Ir a la página...\tCtrl+G",                            \
      L"Przej&dź do strony...\tCtrl+G", L"Ga naa&r pagina...\tCtrl+G",                             \
      L"Př&ejít na stránku...\tCtrl+G", L"Gå till sid&a...\tCtrl+G")                               \
    X(MenuLanguage, L"&Language", L"Ling&ua", L"Sp&rache", L"La&ngue", L"N&yelv", L"Мо&ва",        \
      L"&Limbă", L"I&dioma", L"&Γλώσσα", L"I&dioma", L"&Język", L"&Taal", L"Jazy&k",               \
      L"S&pråk")                                                                                   \
    X(MenuLangEnglish, L"English", L"English", L"English", L"English", L"English",                 \
      L"English", L"English", L"English", L"English", L"English", L"English", L"English",          \
      L"English", L"English")                                                                      \
    X(MenuLangItalian, L"Italiano", L"Italiano", L"Italiano", L"Italiano", L"Italiano",            \
      L"Italiano", L"Italiano", L"Italiano", L"Italiano", L"Italiano", L"Italiano",                \
      L"Italiano", L"Italiano", L"Italiano")                                                       \
    X(MenuLangGerman, L"Deutsch", L"Deutsch", L"Deutsch", L"Deutsch", L"Deutsch",                  \
      L"Deutsch", L"Deutsch", L"Deutsch", L"Deutsch", L"Deutsch", L"Deutsch", L"Deutsch",          \
      L"Deutsch", L"Deutsch")                                                                      \
    X(MenuLangFrench, L"Français", L"Français", L"Français", L"Français", L"Français",             \
      L"Français", L"Français", L"Français", L"Français", L"Français", L"Français",                \
      L"Français", L"Français", L"Français")                                                       \
    X(MenuLangHungarian, L"Magyar", L"Magyar", L"Magyar", L"Magyar", L"Magyar", L"Magyar",         \
      L"Magyar", L"Magyar", L"Magyar", L"Magyar", L"Magyar", L"Magyar", L"Magyar",                 \
      L"Magyar")                                                                                   \
    X(MenuLangUkrainian, L"Українська", L"Українська", L"Українська", L"Українська",               \
      L"Українська", L"Українська", L"Українська", L"Українська", L"Українська",                   \
      L"Українська", L"Українська", L"Українська", L"Українська", L"Українська")                   \
    X(MenuLangRomanian, L"Română", L"Română", L"Română", L"Română", L"Română", L"Română",          \
      L"Română", L"Română", L"Română", L"Română", L"Română", L"Română", L"Română",                 \
      L"Română")                                                                                   \
    X(MenuLangPortuguese, L"Português", L"Português", L"Português", L"Português",                  \
      L"Português", L"Português", L"Português", L"Português", L"Português", L"Português",          \
      L"Português", L"Português", L"Português", L"Português")                                      \
    X(MenuLangGreek, L"Ελληνικά", L"Ελληνικά", L"Ελληνικά", L"Ελληνικά", L"Ελληνικά",              \
      L"Ελληνικά", L"Ελληνικά", L"Ελληνικά", L"Ελληνικά", L"Ελληνικά", L"Ελληνικά",                \
      L"Ελληνικά", L"Ελληνικά", L"Ελληνικά")                                                       \
    X(MenuLangSpanish, L"Español", L"Español", L"Español", L"Español", L"Español",                 \
      L"Español", L"Español", L"Español", L"Español", L"Español", L"Español", L"Español",          \
      L"Español", L"Español")                                                                      \
    X(MenuLangPolish, L"Polski", L"Polski", L"Polski", L"Polski", L"Polski", L"Polski",            \
      L"Polski", L"Polski", L"Polski", L"Polski", L"Polski", L"Polski", L"Polski",                 \
      L"Polski")                                                                                   \
    X(MenuLangDutch, L"Nederlands", L"Nederlands", L"Nederlands", L"Nederlands",                   \
      L"Nederlands", L"Nederlands", L"Nederlands", L"Nederlands", L"Nederlands",                   \
      L"Nederlands", L"Nederlands", L"Nederlands", L"Nederlands", L"Nederlands")                   \
    X(MenuLangCzech, L"Čeština", L"Čeština", L"Čeština", L"Čeština", L"Čeština",                   \
      L"Čeština", L"Čeština", L"Čeština", L"Čeština", L"Čeština", L"Čeština", L"Čeština",          \
      L"Čeština", L"Čeština")                                                                      \
    X(MenuLangSwedish, L"Svenska", L"Svenska", L"Svenska", L"Svenska", L"Svenska",                 \
      L"Svenska", L"Svenska", L"Svenska", L"Svenska", L"Svenska", L"Svenska", L"Svenska",          \
      L"Svenska", L"Svenska")                                                                      \
    X(MenuFullScreen, L"&Full Screen\tF11", L"S&chermo intero\tF11", L"&Vollbild\tF11",            \
      L"Plein &écran\tF11", L"Tel&jes képernyő\tF11", L"На весь &екран\tF11",                      \
      L"Ecr&an complet\tF11", L"Ecrã i&nteiro\tF11", L"Πλήρης οθό&νη\tF11",                        \
      L"Pantalla &completa\tF11", L"Pełny &ekran\tF11", L"&Volledig scherm\tF11",                  \
      L"Celá o&brazovka\tF11", L"&Helskärm\tF11")                                                  \
    X(MenuSync, L"S&ync", L"&Sincronizzazione", L"&Synchronisierung", L"&Synchronisation",         \
      L"&Szinkronizálás", L"&Синхронізація", L"&Sincronizare", L"&Sincronização",                  \
      L"&Συγχρονισμός", L"&Sincronización", L"&Synchronizacja", L"&Synchronisatie",                \
      L"S&ynchronizace", L"&Synkronisering")                                                       \
    X(MenuScrollSync, L"&Scroll Sync\tF7", L"Sync &scorrimento\tF7", L"&Bildlauf-Sync\tF7",        \
      L"Sync du &défilement\tF7", L"&Görgetés-szinkron\tF7",                                       \
      L"Синхронізація &прокручування\tF7", L"Sincronizare &derulare\tF7",                          \
      L"Sincronização do &deslocamento\tF7", L"Συγχρονισμός &κύλισης\tF7",                         \
      L"Sincronización del &desplazamiento\tF7", L"Synchronizacja &przewijania\tF7",               \
      L"&Scrollsynchronisatie\tF7", L"Synchronizace &posouvání\tF7",                               \
      L"&Rullningssynk\tF7")                                                                       \
    X(MenuZoomSync, L"&Zoom Sync\tCtrl+F7", L"Sync &zoom\tCtrl+F7", L"&Zoom-Sync\tStrg+F7",        \
      L"Sync du &zoom\tCtrl+F7", L"&Zoom-szinkron\tCtrl+F7",                                       \
      L"Синхронізація &масштабу\tCtrl+F7", L"Sincronizare &zoom\tCtrl+F7",                         \
      L"Sincronização do &zoom\tCtrl+F7", L"Συγχρονισμός &ζουμ\tCtrl+F7",                          \
      L"Sincronización del &zoom\tCtrl+F7", L"Synchronizacja po&większenia\tCtrl+F7",              \
      L"&Zoomsynchronisatie\tCtrl+F7", L"Synchronizace při&blížení\tCtrl+F7",                      \
      L"&Zoomsynk\tCtrl+F7")                                                                       \
    /* Add AND remove: the command toggles the point on the pages in view, and                     \
       the item is checked while one is there. Every mnemonic is the letter the                    \
       add-only wording already owned in that language, so the Sync popup keeps                    \
       its unique set */                                                                           \
    X(MenuSyncPointHere, L"&Add/Remove Sync Point Here\tShift+F7",                                 \
      L"&Aggiungi/togli punto di sync qui\tShift+F7",                                              \
      L"Sync-Punkt hier setzen/ent&fernen\tUmschalt+F7",                                           \
      L"&Ajouter/retirer un point de sync ici\tMaj+F7",                                            \
      L"Szinkronpont &hozzáadása/eltávolítása itt\tShift+F7",                                      \
      L"&Додати/вилучити точку синхронізації тут\tShift+F7",                                       \
      L"&Adaugă/elimină punct de sincronizare aici\tShift+F7",                                     \
      L"&Adicionar/remover ponto de sincronização aqui\tShift+F7",                                 \
      L"&Προσθήκη/αφαίρεση σημείου συγχρονισμού εδώ\tShift+F7",                                    \
      L"&Añadir/quitar punto de sincronización aquí\tShift+F7",                                    \
      L"&Dodaj/usuń punkt synchronizacji tutaj\tShift+F7",                                         \
      L"Synchronisatiepunt &hier toevoegen/verwijderen\tShift+F7",                                 \
      L"Přidat/odebrat synchronizační bod &sem\tShift+F7",                                         \
      L"Lägg till/ta bort synkpunkt &här\tShift+F7")                                               \
    X(MenuSyncFromBookmarks, L"Sync Points from &Bookmarks", L"Punti di sync dai se&gnalibri",     \
      L"Sync-Punkte aus &Lesezeichen", L"Points de sync depuis les &signets",                      \
      L"Szinkronpontok a &könyvjelzőkből", L"Точки синхронізації із &закладок",                    \
      L"Puncte de sincronizare din &marcaje", L"Pontos de sincronização dos &marcadores",          \
      L"Σημεία συγχρονισμού από σελιδο&δείκτες",                                                   \
      L"Puntos de sincronización desde &marcadores",                                               \
      L"Punkty synchronizacji z &zakładek",                                                        \
      L"Synchronisatiepunten uit &bladwijzers",                                                    \
      L"Synchronizační body ze &záložek",                                                          \
      L"Synkpunkter från &bokmärken")                                                              \
    X(MenuSyncPoints, L"Sync &Points...", L"&Punti di sync...", L"Sync-&Punkte...",                \
      L"&Points de sync...", L"Szinkron&pontok...", L"&Точки синхронізації...",                    \
      L"&Puncte de sincronizare...", L"&Pontos de sincronização...",                               \
      L"&Σημεία συγχρονισμού...", L"&Puntos de sincronización...",                                 \
      L"Punkty &synchronizacji...", L"Synchronisatie&punten...",                                   \
      L"Synchronizační bod&y...", L"Synk&punkter...")                                              \
    X(MenuClearSyncPoints, L"&Clear Sync Points\tCtrl+Shift+F7",                                   \
      L"&Rimuovi punti di sync\tCtrl+Shift+F7",                                                    \
      L"Sync-Punkte &entfernen\tStrg+Umschalt+F7",                                                 \
      L"&Effacer les points de sync\tCtrl+Maj+F7",                                                 \
      L"Szinkronpontok &törlése\tCtrl+Shift+F7",                                                   \
      L"&Очистити точки синхронізації\tCtrl+Shift+F7",                                             \
      L"Șter&ge punctele de sincronizare\tCtrl+Shift+F7",                                          \
      L"&Limpar pontos de sincronização\tCtrl+Shift+F7",                                           \
      L"Εκκα&θάριση σημείων συγχρονισμού\tCtrl+Shift+F7",                                          \
      L"&Borrar puntos de sincronización\tCtrl+Shift+F7",                                          \
      L"Wy&czyść punkty synchronizacji\tCtrl+Shift+F7",                                            \
      L"Synchronisatiepunten &wissen\tCtrl+Shift+F7",                                              \
      L"&Vymazat synchronizační body\tCtrl+Shift+F7",                                              \
      L"Re&nsa synkpunkter\tCtrl+Shift+F7")                                                        \
    X(MenuAlignmentGaps, L"Show Alignment &Gaps", L"&Mostra spazi di allineamento",                \
      L"&Ausrichtungslücken anzeigen", L"Afficher les espaces d'ali&gnement",                      \
      L"&Igazítási hézagok megjelenítése", L"Показувати проміжки &вирівнювання",                   \
      L"Afișează &spațiile de aliniere", L"Mostrar &espaços de alinhamento",                       \
      L"&Εμφάνιση κενών στοίχισης", L"Mostrar &espacios de alineación",                            \
      L"Pokaż odstępy wyrówn&ania", L"&Uitlijningsruimten tonen",                                  \
      L"Zobrazit zarovnávací &mezery", L"Visa &justeringsmellanrum")                               \
    X(MenuSwapPanes, L"S&wap/Rotate Panes\tF8 / Shift+F8", L"Scam&bia/ruota pannelli\tF8 / Maiusc+F8",                    \
      L"Bereiche &tauschen/rotieren\tF8 / Umschalt+F8", L"Éc&hanger/pivoter les panneaux\tF8 / Maj+F8",                   \
      L"Panelek &felcserélése/forgatása\tF8 / Shift+F8",                                                      \
      L"Поміняти міс&цями або обернути панелі\tF8 / Shift+F8", L"&Inversează/rotește panourile\tF8 / Shift+F8",          \
      L"&Trocar/rodar painéis\tF8 / Shift+F8", L"Ενα&λλαγή/περιστροφή πλαισίων\tF8 / Shift+F8",                          \
      L"&Intercambiar/rotar paneles\tF8 / Mayús+F8", L"Za&mień/obróć panele\tF8 / Shift+F8",                             \
      L"&Deelvensters wisselen/roteren\tF8 / Shift+F8", L"P&rohodit/otočit panely\tF8 / Shift+F8",                       \
      L"&Växla/rotera paneler\tF8 / Skift+F8")                                                                \
    X(MenuHelp, L"&Help", L"&?", L"&Hilfe", L"Aid&e", L"Sú&gó", L"&Довідка", L"&Ajutor",           \
      L"&Ajuda", L"&Βοήθεια", L"Ay&uda", L"Pomo&c", L"&Help", L"&Nápověda", L"&Hjälp")             \
    X(MenuAbout, L"&About PDF Side Viewer...", L"&Informazioni su PDF Side Viewer...",             \
      L"&Über PDF Side Viewer...", L"&À propos de PDF Side Viewer...",                             \
      L"&A PDF Side Viewer névjegye...", L"&Про PDF Side Viewer...",                               \
      L"&Despre PDF Side Viewer...", L"&Acerca do PDF Side Viewer...",                             \
      L"&Πληροφορίες για το PDF Side Viewer...", L"&Acerca de PDF Side Viewer...",                 \
      L"&Informacje o PDF Side Viewer...", L"&Info over PDF Side Viewer...",                       \
      L"&O aplikaci PDF Side Viewer...", L"&Om PDF Side Viewer...")                                \
    /* toolbar tooltips */                                                                         \
    X(TipOpenLeft, L"Open left (Ctrl+O)", L"Apri a sinistra (Ctrl+O)",                             \
      L"Links öffnen (Strg+O)", L"Ouvrir à gauche (Ctrl+O)", L"Megnyitás balra (Ctrl+O)",          \
      L"Відкрити ліворуч (Ctrl+O)", L"Deschide la stânga (Ctrl+O)",                                \
      L"Abrir à esquerda (Ctrl+O)", L"Άνοιγμα αριστερά (Ctrl+O)",                                  \
      L"Abrir a la izquierda (Ctrl+O)", L"Otwórz po lewej (Ctrl+O)",                               \
      L"Links openen (Ctrl+O)", L"Otevřít vlevo (Ctrl+O)",                                         \
      L"Öppna till vänster (Ctrl+O)")                                                              \
    X(TipOpenRight, L"Open right (Ctrl+Shift+O)", L"Apri a destra (Ctrl+Shift+O)",                 \
      L"Rechts öffnen (Strg+Umschalt+O)", L"Ouvrir à droite (Ctrl+Maj+O)",                         \
      L"Megnyitás jobbra (Ctrl+Shift+O)", L"Відкрити праворуч (Ctrl+Shift+O)",                     \
      L"Deschide la dreapta (Ctrl+Shift+O)", L"Abrir à direita (Ctrl+Shift+O)",                    \
      L"Άνοιγμα δεξιά (Ctrl+Shift+O)", L"Abrir a la derecha (Ctrl+Shift+O)",                       \
      L"Otwórz po prawej (Ctrl+Shift+O)", L"Rechts openen (Ctrl+Shift+O)",                         \
      L"Otevřít vpravo (Ctrl+Shift+O)", L"Öppna till höger (Ctrl+Shift+O)")                        \
    X(TipOpenCenter, L"Open centre (Ctrl+Shift+M)", L"Apri al centro (Ctrl+Shift+M)",              \
      L"Mitte öffnen (Strg+Umschalt+M)", L"Ouvrir au centre (Ctrl+Maj+M)",                         \
      L"Megnyitás középre (Ctrl+Shift+M)", L"Відкрити по центру (Ctrl+Shift+M)",                   \
      L"Deschide la centru (Ctrl+Shift+M)", L"Abrir ao centro (Ctrl+Shift+M)",                     \
      L"Άνοιγμα στο κέντρο (Ctrl+Shift+M)", L"Abrir en el centro (Ctrl+Shift+M)",                  \
      L"Otwórz na środku (Ctrl+Shift+M)", L"In het midden openen (Ctrl+Shift+M)",                  \
      L"Otevřít uprostřed (Ctrl+Shift+M)", L"Öppna i mitten (Ctrl+Shift+M)")                       \
    X(TipScrollSync, L"Scroll sync (F7)", L"Sync scorrimento (F7)", L"Bildlauf-Sync (F7)",         \
      L"Sync du défilement (F7)", L"Görgetés-szinkron (F7)",                                       \
      L"Синхронізація прокручування (F7)", L"Sincronizare derulare (F7)",                          \
      L"Sincronização do deslocamento (F7)", L"Συγχρονισμός κύλισης (F7)",                         \
      L"Sincronización del desplazamiento (F7)", L"Synchronizacja przewijania (F7)",               \
      L"Scrollsynchronisatie (F7)", L"Synchronizace posouvání (F7)",                               \
      L"Rullningssynk (F7)")                                                                       \
    X(TipZoomSync, L"Zoom sync (Ctrl+F7)", L"Sync zoom (Ctrl+F7)", L"Zoom-Sync (Strg+F7)",         \
      L"Sync du zoom (Ctrl+F7)", L"Zoom-szinkron (Ctrl+F7)",                                       \
      L"Синхронізація масштабу (Ctrl+F7)", L"Sincronizare zoom (Ctrl+F7)",                         \
      L"Sincronização do zoom (Ctrl+F7)", L"Συγχρονισμός ζουμ (Ctrl+F7)",                          \
      L"Sincronización del zoom (Ctrl+F7)", L"Synchronizacja powiększenia (Ctrl+F7)",              \
      L"Zoomsynchronisatie (Ctrl+F7)", L"Synchronizace přiblížení (Ctrl+F7)",                      \
      L"Zoomsynk (Ctrl+F7)")                                                                       \
    X(TipFitWidth, L"Fit width (Ctrl+2)", L"Adatta larghezza (Ctrl+2)",                            \
      L"An Breite anpassen (Strg+2)", L"Ajuster à la largeur (Ctrl+2)",                            \
      L"Igazítás szélességhez (Ctrl+2)", L"За шириною (Ctrl+2)",                                   \
      L"Potrivire la lățime (Ctrl+2)", L"Ajustar à largura (Ctrl+2)",                              \
      L"Προσαρμογή στο πλάτος (Ctrl+2)", L"Ajustar al ancho (Ctrl+2)",                             \
      L"Dopasuj do szerokości (Ctrl+2)", L"Aanpassen aan breedte (Ctrl+2)",                        \
      L"Přizpůsobit šířce (Ctrl+2)", L"Anpassa till bredd (Ctrl+2)")                               \
    X(TipFitPage, L"Fit page (Ctrl+3)", L"Adatta pagina (Ctrl+3)",                                 \
      L"An Seite anpassen (Strg+3)", L"Ajuster à la page (Ctrl+3)",                                \
      L"Igazítás oldalhoz (Ctrl+3)", L"Ціла сторінка (Ctrl+3)",                                    \
      L"Potrivire la pagină (Ctrl+3)", L"Ajustar à página (Ctrl+3)",                               \
      L"Προσαρμογή στη σελίδα (Ctrl+3)", L"Ajustar a la página (Ctrl+3)",                          \
      L"Dopasuj do strony (Ctrl+3)", L"Aanpassen aan pagina (Ctrl+3)",                             \
      L"Přizpůsobit stránce (Ctrl+3)", L"Anpassa till sida (Ctrl+3)")                              \
    X(TipScrollContinuous, L"Continuous scrolling (Ctrl+4)", L"Scorrimento continuo (Ctrl+4)",     \
      L"Fortlaufender Bildlauf (Strg+4)", L"Défilement continu (Ctrl+4)",                          \
      L"Folyamatos görgetés (Ctrl+4)", L"Безперервне прокручування (Ctrl+4)",                      \
      L"Derulare continuă (Ctrl+4)", L"Deslocamento contínuo (Ctrl+4)",                            \
      L"Συνεχής κύλιση (Ctrl+4)", L"Desplazamiento continuo (Ctrl+4)",                             \
      L"Przewijanie ciągłe (Ctrl+4)", L"Doorlopend scrollen (Ctrl+4)",                             \
      L"Plynulé posouvání (Ctrl+4)", L"Kontinuerlig rullning (Ctrl+4)")                            \
    X(TipScrollPaged, L"Page-by-page (Ctrl+5)", L"Pagina per pagina (Ctrl+5)",                     \
      L"Seitenweise (Strg+5)", L"Page par page (Ctrl+5)",                                          \
      L"Oldalankénti görgetés (Ctrl+5)", L"Посторінково (Ctrl+5)",                                 \
      L"Pagină cu pagină (Ctrl+5)", L"Página a página (Ctrl+5)",                                   \
      L"Σελίδα-σελίδα (Ctrl+5)", L"Página a página (Ctrl+5)",                                      \
      L"Strona po stronie (Ctrl+5)", L"Pagina per pagina (Ctrl+5)",                                \
      L"Stránka po stránce (Ctrl+5)", L"Sida för sida (Ctrl+5)")                                   \
    X(TipActualSize, L"Actual size (Ctrl+0)", L"Dimensioni effettive (Ctrl+0)",                    \
      L"Originalgröße (Strg+0)", L"Taille réelle (Ctrl+0)", L"Tényleges méret (Ctrl+0)",           \
      L"Фактичний розмір (Ctrl+0)", L"Dimensiune reală (Ctrl+0)", L"Tamanho real (Ctrl+0)",        \
      L"Πραγματικό μέγεθος (Ctrl+0)", L"Tamaño real (Ctrl+0)",                                     \
      L"Rzeczywisty rozmiar (Ctrl+0)", L"Werkelijke grootte (Ctrl+0)",                             \
      L"Skutečná velikost (Ctrl+0)", L"Verklig storlek (Ctrl+0)")                                  \
    X(TipFind, L"Find (Ctrl+F)", L"Trova (Ctrl+F)", L"Suchen (Strg+F)",                            \
      L"Rechercher (Ctrl+F)", L"Keresés (Ctrl+F)", L"Пошук (Ctrl+F)", L"Căutare (Ctrl+F)",         \
      L"Localizar (Ctrl+F)", L"Εύρεση (Ctrl+F)", L"Buscar (Ctrl+F)", L"Znajdź (Ctrl+F)",           \
      L"Zoeken (Ctrl+F)", L"Najít (Ctrl+F)", L"Sök (Ctrl+F)")                                      \
    /* find bar: toggles and navigation (graphic buttons, tooltip only) */                         \
    X(TipMatchCase, L"Match case", L"Maiuscole/minuscole",                                         \
      L"Groß-/Kleinschreibung beachten", L"Respecter la casse",                                    \
      L"Kis- és nagybetű megkülönböztetése", L"Враховувати регістр",                               \
      L"Ține cont de majuscule și minuscule", L"Diferenciar maiúsculas de minúsculas",             \
      L"Διάκριση πεζών/κεφαλαίων", L"Coincidir mayúsculas y minúsculas",                           \
      L"Uwzględnij wielkość liter", L"Hoofdlettergevoelig",                                        \
      L"Rozlišovat malá a velká písmena", L"Matcha skiftläge")                                     \
    X(TipWholeWord, L"Match whole word", L"Parola intera", L"Nur ganzes Wort suchen",              \
      L"Mot entier", L"Csak teljes szó", L"Лише слово цілком", L"Numai cuvinte întregi",           \
      L"Apenas palavras inteiras", L"Μόνο ολόκληρες λέξεις", L"Solo palabras completas",           \
      L"Tylko całe wyrazy", L"Volledig woord", L"Pouze celá slova", L"Matcha hela ord")            \
    X(TipRegex, L"Use regular expression", L"Espressione regolare", L"Regulärer Ausdruck",         \
      L"Expression régulière", L"Reguláris kifejezés", L"Регулярний вираз",                        \
      L"Expresie regulată", L"Expressão regular", L"Κανονική έκφραση", L"Expresión regular",       \
      L"Wyrażenie regularne", L"Reguliere expressie", L"Regulární výraz", L"Reguljärt uttryck")    \
    X(TipFindNext, L"Next match (F3)", L"Risultato successivo (F3)", L"Nächster Treffer (F3)",     \
      L"Résultat suivant (F3)", L"Következő találat (F3)", L"Наступний збіг (F3)",                 \
      L"Rezultatul următor (F3)", L"Ocorrência seguinte (F3)", L"Επόμενο αποτέλεσμα (F3)",         \
      L"Coincidencia siguiente (F3)", L"Następne wystąpienie (F3)", L"Volgend resultaat (F3)",     \
      L"Další výskyt (F3)", L"Nästa träff (F3)")                                                   \
    X(TipFindPrev, L"Previous match (Shift+F3)", L"Risultato precedente (Shift+F3)",               \
      L"Vorheriger Treffer (Umschalt+F3)", L"Résultat précédent (Maj+F3)",                         \
      L"Előző találat (Shift+F3)", L"Попередній збіг (Shift+F3)",                                  \
      L"Rezultatul anterior (Shift+F3)", L"Ocorrência anterior (Shift+F3)",                        \
      L"Προηγούμενο αποτέλεσμα (Shift+F3)", L"Coincidencia anterior (Shift+F3)",                   \
      L"Poprzednie wystąpienie (Shift+F3)", L"Vorig resultaat (Shift+F3)",                         \
      L"Předchozí výskyt (Shift+F3)", L"Föregående träff (Shift+F3)")                              \
    X(TipFindClose, L"Close find bar (Esc)", L"Chiudi la barra di ricerca (Esc)",                  \
      L"Suchleiste schließen (Esc)", L"Fermer la barre de recherche (Échap)",                      \
      L"Keresősáv bezárása (Esc)", L"Закрити панель пошуку (Esc)",                                 \
      L"Închide bara de căutare (Esc)", L"Fechar a barra de localização (Esc)",                    \
      L"Κλείσιμο γραμμής εύρεσης (Esc)", L"Cerrar la barra de búsqueda (Esc)",                     \
      L"Zamknij pasek wyszukiwania (Esc)", L"Zoekbalk sluiten (Esc)",                              \
      L"Zavřít panel hledání (Esc)", L"Stäng sökfältet (Esc)")                                     \
    /* Shown IN the match counter when a regex does not compile, so it has to                      \
       fit a ~76 DIP box in fourteen languages: one word, and the context (the                     \
       regex toggle is latched, the pattern is in the box next to it) carries                      \
       the rest. A silent "0" would read as "no matches", which is a lie. */                       \
    X(FindBadPattern, L"Error", L"Errore", L"Fehler", L"Erreur", L"Hiba", L"Помилка",              \
      L"Eroare", L"Erro", L"Σφάλμα", L"Error", L"Błąd", L"Fout", L"Chyba", L"Fel")                 \
    X(TipOutline, L"Outline (F9)", L"Segnalibri (F9)", L"Lesezeichen (F9)", L"Signets (F9)",       \
      L"Könyvjelzők (F9)", L"Закладки (F9)", L"Marcaje (F9)", L"Marcadores (F9)",                  \
      L"Σελιδοδείκτες (F9)", L"Marcadores (F9)", L"Zakładki (F9)", L"Bladwijzers (F9)",            \
      L"Záložky (F9)", L"Bokmärken (F9)")                                                          \
    X(TipFullScreen, L"Full screen (F11)", L"Schermo intero (F11)", L"Vollbild (F11)",             \
      L"Plein écran (F11)", L"Teljes képernyő (F11)", L"На весь екран (F11)",                      \
      L"Ecran complet (F11)", L"Ecrã inteiro (F11)", L"Πλήρης οθόνη (F11)",                        \
      L"Pantalla completa (F11)", L"Pełny ekran (F11)", L"Volledig scherm (F11)",                  \
      L"Celá obrazovka (F11)", L"Helskärm (F11)")                                                  \
    X(TipSyncPointHere, L"Add or remove a sync point here (Shift+F7)",                             \
      L"Aggiungi o togli un punto di sync qui (Shift+F7)",                                         \
      L"Sync-Punkt hier setzen oder entfernen (Umschalt+F7)",                                      \
      L"Ajouter ou retirer un point de sync ici (Maj+F7)",                                         \
      L"Szinkronpont hozzáadása vagy eltávolítása itt (Shift+F7)",                                 \
      L"Додати або вилучити точку синхронізації тут (Shift+F7)",                                   \
      L"Adaugă sau elimină un punct de sincronizare aici (Shift+F7)",                              \
      L"Adicionar ou remover um ponto de sincronização aqui (Shift+F7)",                           \
      L"Προσθήκη ή αφαίρεση σημείου συγχρονισμού εδώ (Shift+F7)",                                  \
      L"Añadir o quitar un punto de sincronización aquí (Shift+F7)",                               \
      L"Dodaj lub usuń punkt synchronizacji tutaj (Shift+F7)",                                     \
      L"Synchronisatiepunt hier toevoegen of verwijderen (Shift+F7)",                              \
      L"Přidat nebo odebrat synchronizační bod zde (Shift+F7)",                                    \
      L"Lägg till eller ta bort synkpunkt här (Shift+F7)")                                         \
    X(TipSyncFromBookmarks, L"Sync points from bookmarks", L"Punti di sync dai segnalibri",        \
      L"Sync-Punkte aus Lesezeichen", L"Points de sync depuis les signets",                        \
      L"Szinkronpontok a könyvjelzőkből", L"Точки синхронізації із закладок",                      \
      L"Puncte de sincronizare din marcaje", L"Pontos de sincronização dos marcadores",            \
      L"Σημεία συγχρονισμού από σελιδοδείκτες",                                                    \
      L"Puntos de sincronización desde marcadores", L"Punkty synchronizacji z zakładek",           \
      L"Synchronisatiepunten uit bladwijzers", L"Synchronizační body ze záložek",                  \
      L"Synkpunkter från bokmärken")                                                               \
    X(TipSyncPoints, L"Sync points...", L"Punti di sync...", L"Sync-Punkte...",                    \
      L"Points de sync...", L"Szinkronpontok...", L"Точки синхронізації...",                       \
      L"Puncte de sincronizare...", L"Pontos de sincronização...",                                 \
      L"Σημεία συγχρονισμού...", L"Puntos de sincronización...",                                   \
      L"Punkty synchronizacji...", L"Synchronisatiepunten...",                                     \
      L"Synchronizační body...", L"Synkpunkter...")                                                \
    X(TipClearSyncPoints, L"Clear sync points (Ctrl+Shift+F7)",                                    \
      L"Rimuovi punti di sync (Ctrl+Shift+F7)",                                                    \
      L"Sync-Punkte entfernen (Strg+Umschalt+F7)",                                                 \
      L"Effacer les points de sync (Ctrl+Maj+F7)",                                                 \
      L"Szinkronpontok törlése (Ctrl+Shift+F7)",                                                   \
      L"Очистити точки синхронізації (Ctrl+Shift+F7)",                                             \
      L"Șterge punctele de sincronizare (Ctrl+Shift+F7)",                                          \
      L"Limpar pontos de sincronização (Ctrl+Shift+F7)",                                           \
      L"Εκκαθάριση σημείων συγχρονισμού (Ctrl+Shift+F7)",                                          \
      L"Borrar puntos de sincronización (Ctrl+Shift+F7)",                                          \
      L"Wyczyść punkty synchronizacji (Ctrl+Shift+F7)",                                            \
      L"Synchronisatiepunten wissen (Ctrl+Shift+F7)",                                              \
      L"Vymazat synchronizační body (Ctrl+Shift+F7)",                                              \
      L"Rensa synkpunkter (Ctrl+Shift+F7)")                                                        \
    X(TipAlignmentGaps, L"Show alignment gaps", L"Mostra spazi di allineamento",                   \
      L"Ausrichtungslücken anzeigen", L"Afficher les espaces d'alignement",                        \
      L"Igazítási hézagok megjelenítése", L"Показувати проміжки вирівнювання",                     \
      L"Afișează spațiile de aliniere", L"Mostrar espaços de alinhamento",                         \
      L"Εμφάνιση κενών στοίχισης", L"Mostrar espacios de alineación",                              \
      L"Pokaż odstępy wyrównania", L"Uitlijningsruimten tonen",                                    \
      L"Zobrazit zarovnávací mezery", L"Visa justeringsmellanrum")                                 \
    X(TipSwapPanes, L"Swap/rotate panes (F8 / Shift+F8)",                                          \
      L"Scambia/ruota pannelli (F8 / Maiusc+F8)",                                                  \
      L"Bereiche tauschen/rotieren (F8 / Umschalt+F8)",                                            \
      L"Échanger/pivoter les panneaux (F8 / Maj+F8)",                                              \
      L"Panelek felcserélése/forgatása (F8 / Shift+F8)",                                           \
      L"Поміняти місцями або обернути панелі (F8 / Shift+F8)",                                     \
      L"Inversează/rotește panourile (F8 / Shift+F8)",                                             \
      L"Trocar/rodar painéis (F8 / Shift+F8)",                                                     \
      L"Εναλλαγή/περιστροφή πλαισίων (F8 / Shift+F8)",                                             \
      L"Intercambiar/rotar paneles (F8 / Mayús+F8)",                                               \
      L"Zamień/obróć panele (F8 / Shift+F8)",                                                      \
      L"Deelvensters wisselen/roteren (F8 / Shift+F8)",                                            \
      L"Prohodit/otočit panely (F8 / Shift+F8)",                                                   \
      L"Växla/rotera paneler (F8 / Skift+F8)")                                                     \
    /* toolbar text options (Internet Explorer's exact wording) + short       */                   \
    /* per-button labels for the "below"/"selective on right" modes           */                   \
    X(MenuToolbarTextBelow, L"Sho&w text labels", L"&Mostra etichette di testo",                   \
      L"Te&xtbeschriftungen anzeigen", L"Afficher les libellés de te&xte",                         \
      L"Sz&öveges címkék megjelenítése", L"Відобра&жати текстові підписи",                         \
      L"Afișea&ză etichetele text", L"&Mostrar etiquetas de texto",                                \
      L"Εμφάνιση &ετικετών κειμένου", L"&Mostrar etiquetas de texto",                              \
      L"&Pokaż etykiety tekstowe", L"&Tekstlabels weergeven",                                      \
      L"Zobrazit &textové popisky", L"Visa te&xtetiketter")                                        \
    X(MenuToolbarTextRight, L"Selecti&ve text on right", L"Testo selettivo a &destra",             \
      L"Ausge&wählter Text rechts", L"Texte sélectif à &droite",                                   \
      L"Szelektív szöveg &jobbra", L"Вибірковий текст право&руч",                                  \
      L"Text selectiv la &dreapta", L"Te&xto seletivo à direita",                                  \
      L"Επιλεκτικό κείμενο &δεξιά", L"Te&xto selectivo a la derecha",                              \
      L"Tekst &wybiórczo po prawej", L"Selectieve tekst &rechts",                                  \
      L"Výběrový text v&pravo", L"S&elektiv text till höger")                                      \
    X(MenuToolbarTextNone, L"&No text labels", L"&Nessuna etichetta di testo",                     \
      L"&Keine Textbeschriftungen", L"Auc&un libellé de texte",                                    \
      L"&Nincs szöveges címke", L"&Без текстових підписів", L"&Fără etichete text",                \
      L"&Sem etiquetas de texto", L"&Χωρίς ετικέτες κειμένου",                                     \
      L"&Sin etiquetas de texto", L"Bez etykiet t&ekstowych",                                      \
      L"Geen tekstlabel&s", L"&Bez textových popisků", L"I&nga textetiketter")                     \
    X(LblOpenLeft, L"Left", L"Sinistra", L"Links", L"Gauche", L"Bal", L"Ліворуч", L"Stânga",       \
      L"Esquerda", L"Αριστερά", L"Izquierda", L"Lewy", L"Links", L"Vlevo", L"Vänster")             \
    X(LblOpenRight, L"Right", L"Destra", L"Rechts", L"Droite", L"Jobb", L"Праворуч",               \
      L"Dreapta", L"Direita", L"Δεξιά", L"Derecha", L"Prawy", L"Rechts", L"Vpravo",                \
      L"Höger")                                                                                    \
    X(LblOpenCenter, L"Centre", L"Centro", L"Mitte", L"Centre", L"Közép", L"Центр", L"Centru",     \
      L"Centro", L"Κέντρο", L"Centro", L"Środek", L"Midden", L"Střed", L"Mitten")                  \
    X(LblScrollSync, L"Scroll sync", L"Sync scorr.", L"Bildlauf-Sync", L"Sync défil.",             \
      L"Görg.-szinkron", L"Синхр. прокруч.", L"Sinc. derulare", L"Sinc. desloc.",                  \
      L"Συγχρ. κύλισης", L"Sinc. despl.", L"Synchr. przewij.", L"Scrollsync",                      \
      L"Synchr. posuv", L"Rullningssynk")                                                          \
    X(LblZoomSync, L"Zoom sync", L"Sync zoom", L"Zoom-Sync", L"Sync zoom", L"Zoom-szinkron",       \
      L"Синхр. масшт.", L"Sinc. zoom", L"Sinc. zoom", L"Συγχρ. ζουμ", L"Sinc. zoom",               \
      L"Synchr. powiększ.", L"Zoomsync", L"Synchr. přibl.", L"Zoomsynk")                           \
    X(LblActualSize, L"100%", L"100%", L"100%", L"100%", L"100%", L"100%", L"100%", L"100%",       \
      L"100%", L"100%", L"100%", L"100%", L"100%", L"100%")                                        \
    X(LblFitWidth, L"Width", L"Larghezza", L"Breite", L"Largeur", L"Szélesség", L"Ширина",         \
      L"Lățime", L"Largura", L"Πλάτος", L"Ancho", L"Szerokość", L"Breedte", L"Šířka",              \
      L"Bredd")                                                                                    \
    X(LblFitPage, L"Page", L"Pagina", L"Seite", L"Page", L"Oldal", L"Сторінка", L"Pagină",         \
      L"Página", L"Σελίδα", L"Página", L"Strona", L"Pagina", L"Stránka", L"Sida")                  \
    X(LblScrollContinuous, L"Continuous", L"Continuo", L"Fortlaufend", L"Continu",                 \
      L"Folyamatos", L"Безперервно", L"Continuu", L"Contínuo", L"Συνεχής", L"Continuo",            \
      L"Ciągłe", L"Doorlopend", L"Plynulé", L"Kontinuerlig")                                       \
    X(LblScrollPaged, L"Paged", L"A pagine", L"Seitenweise", L"Par page", L"Oldalanként",          \
      L"Посторінково", L"Pe pagini", L"Por página", L"Ανά σελίδα", L"Por página",                  \
      L"Po stronie", L"Per pagina", L"Po stránce", L"Sidvis")                                      \
    X(LblFind, L"Find", L"Trova", L"Suchen", L"Rechercher", L"Keresés", L"Пошук", L"Căutare",      \
      L"Localizar", L"Εύρεση", L"Buscar", L"Znajdź", L"Zoeken", L"Najít", L"Sök")                  \
    X(LblOutline, L"Outline", L"Segnalibri", L"Lesezeichen", L"Signets", L"Könyvjelzők",           \
      L"Закладки", L"Marcaje", L"Marcadores", L"Σελιδοδείκτες", L"Marcadores",                     \
      L"Zakładki", L"Bladwijzers", L"Záložky", L"Bokmärken")                                       \
    X(LblFullScreen, L"Full screen", L"Schermo int.", L"Vollbild", L"Plein écran",                 \
      L"Teljes kép.", L"Весь екран", L"Ecran compl.", L"Ecrã inteiro", L"Πλήρης οθ.",              \
      L"Pant. compl.", L"Pełny ekran", L"Volledig sch.", L"Celá obraz.", L"Helskärm")              \
    /* A noun, like the check buttons around it: the label names the STATE the                     \
       pressed button reports, not the action of one of its two directions */                      \
    X(LblSyncPoint, L"Sync point", L"Punto sync", L"Sync-Punkt", L"Point sync",                    \
      L"Szinkronpont", L"Точка синх.", L"Punct sinc.", L"Ponto sinc.", L"Σημείο συγχρ.",           \
      L"Punto sinc.", L"Punkt synch.", L"Syncpunt", L"Synchr. bod", L"Synkpunkt")                  \
    X(LblSyncFromBookmarks, L"Bookmarks", L"Da segnalibri", L"Aus Lesezeichen",                    \
      L"Depuis signets", L"Könyvjelzőkből", L"Із закладок", L"Din marcaje",                        \
      L"Dos marcadores", L"Από σελιδοδ.", L"De marcadores", L"Z zakładek",                         \
      L"Bladwijzers", L"Ze záložek", L"Från bokm.")                                                \
    X(LblSyncPoints, L"Points", L"Punti", L"Punkte", L"Points", L"Pontok", L"Точки",               \
      L"Puncte", L"Pontos", L"Σημεία", L"Puntos", L"Punkty", L"Punten", L"Body",                   \
      L"Punkter")                                                                                  \
    X(LblClearSyncPoints, L"Clear", L"Rimuovi", L"Entfernen", L"Effacer", L"Törlés",               \
      L"Очистити", L"Șterge", L"Limpar", L"Εκκαθάριση", L"Borrar", L"Wyczyść", L"Wissen",          \
      L"Vymazat", L"Rensa")                                                                        \
    X(LblAlignmentGaps, L"Gaps", L"Spazi", L"Lücken", L"Espaces", L"Hézagok", L"Проміжки",         \
      L"Spații", L"Espaços", L"Κενά", L"Espacios", L"Odstępy", L"Ruimten", L"Mezery",              \
      L"Mellanrum")                                                                                \
    /* nl: "vensters" would be 2/3 WINDOWS - the pane is a "deelvenster" here                      \
       and in every other Dutch string, abbreviated only to keep the button                        \
       narrow (the labels set BTNS_AUTOSIZE widths) */                                             \
    X(LblPanesTwo, L"2 panes", L"2 pannelli", L"2 Bereiche", L"2 panneaux", L"2 panel",            \
      L"2 панелі", L"2 panouri", L"2 painéis", L"2 πλαίσια", L"2 paneles", L"2 panele",            \
      L"2 deelvenst.", L"2 panely", L"2 paneler")                                                  \
    X(LblPanesThree, L"3 panes", L"3 pannelli", L"3 Bereiche", L"3 panneaux", L"3 panel",          \
      L"3 панелі", L"3 panouri", L"3 painéis", L"3 πλαίσια", L"3 paneles", L"3 panele",            \
      L"3 deelvenst.", L"3 panely", L"3 paneler")                                                  \
    X(LblSwapPanes, L"Swap", L"Scambia", L"Tauschen", L"Échanger", L"Csere", L"Обміняти",          \
      L"Inversează", L"Trocar", L"Εναλλαγή", L"Intercambiar", L"Zamień", L"Wisselen",              \
      L"Prohodit", L"Växla")                                                                       \
    /* synctex feedback: the status bar, except the elevation REFUSAL below,  */              \
    /* which is a message box - the status bar can be hidden and a silent     */              \
    /* refusal would look like a broken Ctrl+click.                           */              \
    X(SyncTexNoData, L"SyncTeX: no .synctex file for this document",                               \
      L"SyncTeX: nessun file .synctex per questo documento",                                       \
      L"SyncTeX: keine .synctex-Datei für dieses Dokument",                                        \
      L"SyncTeX : aucun fichier .synctex pour ce document",                                        \
      L"SyncTeX: nincs .synctex fájl ehhez a dokumentumhoz",                                       \
      L"SyncTeX: немає файлу .synctex для цього документа",                                        \
      L"SyncTeX: niciun fișier .synctex pentru acest document",                                    \
      L"SyncTeX: nenhum ficheiro .synctex para este documento",                                    \
      L"SyncTeX: δεν υπάρχει αρχείο .synctex για αυτό το έγγραφο",                                 \
      L"SyncTeX: no hay archivo .synctex para este documento",                                     \
      L"SyncTeX: brak pliku .synctex dla tego dokumentu",                                          \
      L"SyncTeX: geen .synctex-bestand voor dit document",                                         \
      L"SyncTeX: pro tento dokument neexistuje soubor .synctex",                                   \
      L"SyncTeX: ingen .synctex-fil för det här dokumentet")                                       \
    X(SyncTexNoMatch, L"SyncTeX: nothing found at this position",                                  \
      L"SyncTeX: nessun risultato in questa posizione",                                            \
      L"SyncTeX: an dieser Position nichts gefunden",                                              \
      L"SyncTeX : rien trouvé à cette position",                                                   \
      L"SyncTeX: nincs találat ezen a pozíción",                                                   \
      L"SyncTeX: нічого не знайдено в цій позиції",                                                \
      L"SyncTeX: nimic găsit la această poziție",                                                  \
      L"SyncTeX: nada encontrado nesta posição",                                                   \
      L"SyncTeX: δεν βρέθηκε τίποτα σε αυτήν τη θέση",                                             \
      L"SyncTeX: no se encontró nada en esta posición",                                            \
      L"SyncTeX: nic nie znaleziono w tej pozycji",                                                \
      L"SyncTeX: niets gevonden op deze positie",                                                  \
      L"SyncTeX: na této pozici nebylo nic nalezeno",                                              \
      L"SyncTeX: inget hittades på den här positionen")                                            \
    X(SyncTexForwardMiss, L"SyncTeX: source line not found in this document",                      \
      L"SyncTeX: riga sorgente non trovata in questo documento",                                   \
      L"SyncTeX: Quellzeile in diesem Dokument nicht gefunden",                                    \
      L"SyncTeX : ligne source introuvable dans ce document",                                      \
      L"SyncTeX: a forrássor nem található ebben a dokumentumban",                                 \
      L"SyncTeX: рядок джерела не знайдено в цьому документі",                                     \
      L"SyncTeX: linia sursă nu a fost găsită în acest document",                                  \
      L"SyncTeX: linha de origem não encontrada neste documento",                                  \
      L"SyncTeX: η γραμμή προέλευσης δεν βρέθηκε σε αυτό το έγγραφο",                              \
      L"SyncTeX: línea de origen no encontrada en este documento",                                 \
      L"SyncTeX: nie znaleziono wiersza źródłowego w tym dokumencie",                              \
      L"SyncTeX: bronregel niet gevonden in dit document",                                         \
      L"SyncTeX: zdrojový řádek nebyl v tomto dokumentu nalezen",                                  \
      L"SyncTeX: källraden hittades inte i det här dokumentet")                                    \
    X(SyncTexEditorError, L"SyncTeX: could not launch the editor",                                 \
      L"SyncTeX: impossibile avviare l'editor",                                                    \
      L"SyncTeX: Editor konnte nicht gestartet werden",                                            \
      L"SyncTeX : impossible de lancer l'éditeur",                                                 \
      L"SyncTeX: nem sikerült elindítani a szerkesztőt",                                           \
      L"SyncTeX: не вдалося запустити редактор",                                                   \
      L"SyncTeX: nu s-a putut lansa editorul",                                                     \
      L"SyncTeX: não foi possível iniciar o editor",                                               \
      L"SyncTeX: δεν ήταν δυνατή η εκκίνηση του επεξεργαστή",                                      \
      L"SyncTeX: no se pudo iniciar el editor",                                                    \
      L"SyncTeX: nie można uruchomić edytora",                                                     \
      L"SyncTeX: kan de editor niet starten",                                                      \
      L"SyncTeX: editor se nepodařilo spustit",                                                    \
      L"SyncTeX: det gick inte att starta redigeraren")                                            \
    /* A REFUSAL, not a failure: an elevated instance must not run a command line */               \
    /* that unelevated code of the same user can rewrite (see LaunchInverseSearch). */             \
    /* Phrased as a REQUIREMENT, deliberately: the same message is shown when the */               \
    /* elevation query itself fails, where "you are an administrator" would be a */                \
    /* claim we cannot make - and "restart normally" would be a promise we cannot */               \
    /* keep with UAC disabled or under the built-in Administrator account. */                      \
    X(SyncTexElevated,                                                                             \
      L"SyncTeX: inverse search requires PDF Side Viewer to run without administrator "            \
      L"privileges.",                                                                              \
      L"SyncTeX: la ricerca inversa richiede che PDF Side Viewer sia eseguito senza "              \
      L"privilegi di amministratore.",                                                             \
      L"SyncTeX: Die Rückwärtssuche setzt voraus, dass PDF Side Viewer ohne "                      \
      L"Administratorrechte ausgeführt wird.",                                                     \
      L"SyncTeX : la recherche inverse exige que PDF Side Viewer s'exécute sans "                  \
      L"privilèges d'administrateur.",                                                             \
      L"SyncTeX: a fordított kereséshez a PDF Side Viewert rendszergazdai jogosultságok "          \
      L"nélkül kell futtatni.",                                                                    \
      L"SyncTeX: зворотний пошук вимагає, щоб PDF Side Viewer працював без прав "                   \
      L"адміністратора.",                                                                          \
      L"SyncTeX: căutarea inversă necesită ca PDF Side Viewer să ruleze fără privilegii "           \
      L"de administrator.",                                                                        \
      L"SyncTeX: a pesquisa inversa exige que o PDF Side Viewer seja executado sem "                \
      L"privilégios de administrador.",                                                            \
      L"SyncTeX: η αντίστροφη αναζήτηση απαιτεί το PDF Side Viewer να εκτελείται χωρίς "            \
      L"δικαιώματα διαχειριστή.",                                                                  \
      L"SyncTeX: la búsqueda inversa requiere que PDF Side Viewer se ejecute sin "                  \
      L"privilegios de administrador.",                                                            \
      L"SyncTeX: wyszukiwanie wsteczne wymaga uruchomienia PDF Side Viewer bez "                    \
      L"uprawnień administratora.",                                                                \
      L"SyncTeX: omgekeerd zoeken vereist dat PDF Side Viewer zonder "                              \
      L"beheerdersrechten wordt uitgevoerd.",                                                      \
      L"SyncTeX: zpětné hledání vyžaduje, aby PDF Side Viewer běžel bez oprávnění "                 \
      L"správce.",                                                                                 \
      L"SyncTeX: omvänd sökning kräver att PDF Side Viewer körs utan "                              \
      L"administratörsbehörighet.")                                                                \
    /* status bar ("Left: " + "3 / 42" is composed in code) */                                     \
    X(StatusLeftPrefix, L"Left: ", L"Sinistra: ", L"Links: ", L"Gauche : ", L"Bal: ",              \
      L"Ліворуч: ", L"Stânga: ", L"Esquerda: ", L"Αριστερά: ", L"Izquierda: ", L"Lewy: ",          \
      L"Links: ", L"Vlevo: ", L"Vänster: ")                                                        \
    X(StatusRightPrefix, L"Right: ", L"Destra: ", L"Rechts: ", L"Droite : ", L"Jobb: ",            \
      L"Праворуч: ", L"Dreapta: ", L"Direita: ", L"Δεξιά: ", L"Derecha: ", L"Prawy: ",             \
      L"Rechts: ", L"Vpravo: ", L"Höger: ")                                                        \
    X(StatusCenterPrefix, L"Centre: ", L"Centro: ", L"Mitte: ", L"Centre : ", L"Közép: ",          \
      L"Центр: ", L"Centru: ", L"Centro: ", L"Κέντρο: ", L"Centro: ", L"Środek: ",                 \
      L"Midden: ", L"Střed: ", L"Mitten: ")                                                        \
    X(StatusLeftNoDoc, L"Left: —", L"Sinistra: —", L"Links: —", L"Gauche : —", L"Bal: —",          \
      L"Ліворуч: —", L"Stânga: —", L"Esquerda: —", L"Αριστερά: —", L"Izquierda: —",                \
      L"Lewy: —", L"Links: —", L"Vlevo: —", L"Vänster: —")                                         \
    X(StatusRightNoDoc, L"Right: —", L"Destra: —", L"Rechts: —", L"Droite : —", L"Jobb: —",        \
      L"Праворуч: —", L"Dreapta: —", L"Direita: —", L"Δεξιά: —", L"Derecha: —",                    \
      L"Prawy: —", L"Rechts: —", L"Vpravo: —", L"Höger: —")                                        \
    X(StatusCenterNoDoc, L"Centre: —", L"Centro: —", L"Mitte: —", L"Centre : —", L"Közép: —",      \
      L"Центр: —", L"Centru: —", L"Centro: —", L"Κέντρο: —", L"Centro: —", L"Środek: —",           \
      L"Midden: —", L"Střed: —", L"Mitten: —")                                                     \
    X(StatusSyncBoth, L"Sync: scroll+zoom", L"Sync: scorrimento+zoom",                             \
      L"Sync: Bildlauf+Zoom", L"Sync : défilement+zoom", L"Szinkron: görgetés+zoom",               \
      L"Синхр.: прокрутка+масштаб", L"Sinc.: derulare+zoom", L"Sinc.: deslocamento+zoom",          \
      L"Συγχρ.: κύλιση+ζουμ", L"Sinc.: desplazamiento+zoom",                                       \
      L"Synchr.: przewijanie+zoom", L"Sync: scrollen+zoom", L"Synchr.: posuv+zoom",                \
      L"Synk: rullning+zoom")                                                                      \
    X(StatusSyncScroll, L"Sync: scroll", L"Sync: scorrimento", L"Sync: Bildlauf",                  \
      L"Sync : défilement", L"Szinkron: görgetés", L"Синхр.: прокрутка",                           \
      L"Sinc.: derulare", L"Sinc.: deslocamento", L"Συγχρ.: κύλιση",                               \
      L"Sinc.: desplazamiento", L"Synchr.: przewijanie", L"Sync: scrollen",                        \
      L"Synchr.: posuv", L"Synk: rullning")                                                        \
    X(StatusSyncZoom, L"Sync: zoom", L"Sync: zoom", L"Sync: Zoom", L"Sync : zoom",                 \
      L"Szinkron: zoom", L"Синхр.: масштаб", L"Sinc.: zoom", L"Sinc.: zoom",                       \
      L"Συγχρ.: ζουμ", L"Sinc.: zoom", L"Synchr.: zoom", L"Sync: zoom",                            \
      L"Synchr.: zoom", L"Synk: zoom")                                                             \
    X(StatusSyncOff, L"Sync: off", L"Sync: disattivata", L"Sync: aus", L"Sync : désactivée",       \
      L"Szinkron: ki", L"Синхр.: вимкнено", L"Sinc.: dezactivată", L"Sinc.: desativada",           \
      L"Συγχρ.: ανενεργός", L"Sinc.: desactivada", L"Synchr.: wyłączona", L"Sync: uit",            \
      L"Synchr.: vypnuto", L"Synk: av")                                                            \
    /* sync points (status cell suffix is composed in code: pre + count + post) */                 \
    X(StatusSyncPtsPre, L" · ", L" · ", L" · ", L" · ", L" · ", L" · ", L" · ", L" · ",            \
      L" · ", L" · ", L" · ", L" · ", L" · ", L" · ")                                              \
    X(StatusSyncPtsPost, L" pts", L" punti", L" Punkte", L" points", L" pont", L" точок",          \
      L" puncte", L" pontos", L" σημεία", L" puntos", L" pkt", L" punten", L" bodů",               \
      L" punkter")                                                                                 \
    X(SyncPtsGenerated, L"Sync points from bookmarks: ", L"Punti di sync dai segnalibri: ",        \
      L"Sync-Punkte aus Lesezeichen: ", L"Points de sync depuis les signets : ",                   \
      L"Szinkronpontok a könyvjelzőkből: ", L"Точки синхронізації із закладок: ",                  \
      L"Puncte de sincronizare din marcaje: ", L"Pontos de sincronização dos marcadores: ",        \
      L"Σημεία συγχρονισμού από σελιδοδείκτες: ",                                                  \
      L"Puntos de sincronización desde marcadores: ",                                              \
      L"Punkty synchronizacji z zakładek: ",                                                       \
      L"Synchronisatiepunten uit bladwijzers: ",                                                   \
      L"Synchronizační body ze záložek: ",                                                         \
      L"Synkpunkter från bokmärken: ")                                                             \
    X(SyncPtsNoMatch, L"Sync points: no matching numbered bookmarks",                              \
      L"Punti di sync: nessun segnalibro numerato in comune",                                      \
      L"Sync-Punkte: keine übereinstimmenden nummerierten Lesezeichen",                            \
      L"Points de sync : aucun signet numéroté correspondant",                                     \
      L"Szinkronpontok: nincs egyező számozott könyvjelző",                                        \
      L"Точки синхронізації: немає збіжних нумерованих закладок",                                  \
      L"Puncte de sincronizare: niciun marcaj numerotat corespondent",                             \
      L"Pontos de sincronização: sem marcadores numerados correspondentes",                        \
      L"Σημεία συγχρονισμού: κανένας κοινός αριθμημένος σελιδοδείκτης",                            \
      L"Puntos de sincronización: sin marcadores numerados coincidentes",                          \
      L"Punkty synchronizacji: brak pasujących numerowanych zakładek",                             \
      L"Synchronisatiepunten: geen overeenkomende genummerde bladwijzers",                         \
      L"Synchronizační body: žádné odpovídající číslované záložky",                                \
      L"Synkpunkter: inga matchande numrerade bokmärken")                                          \
    /* window title */                                                                             \
    X(TitleScrollSyncTag, L"  [scroll sync]", L"  [sync scorrimento]", L"  [Bildlauf-Sync]",       \
      L"  [sync défilement]", L"  [görgetés-szinkron]", L"  [синхр. прокручування]",               \
      L"  [sinc. derulare]", L"  [sinc. deslocamento]", L"  [συγχρ. κύλισης]",                     \
      L"  [sinc. desplazamiento]", L"  [synchr. przewijania]", L"  [scrollsync]",                  \
      L"  [synchr. posouvání]", L"  [rullningssynk]")                                              \
    X(TitleZoomSyncTag, L"  [zoom sync]", L"  [sync zoom]", L"  [Zoom-Sync]",                      \
      L"  [sync zoom]", L"  [zoom-szinkron]", L"  [синхр. масштабу]", L"  [sinc. zoom]",           \
      L"  [sinc. zoom]", L"  [συγχρ. ζουμ]", L"  [sinc. zoom]",                                    \
      L"  [synchr. powiększenia]", L"  [zoomsync]", L"  [synchr. přiblížení]",                     \
      L"  [zoomsynk]")                                                                             \
    /* open dialog */                                                                              \
    X(OpenDlgTitleLeft, L"Open document in left pane", L"Apri documento nel pannello sinistro",    \
      L"Dokument im linken Bereich öffnen",                                                        \
      L"Ouvrir un document dans le panneau gauche",                                                \
      L"Dokumentum megnyitása a bal panelen",                                                      \
      L"Відкрити документ у лівій панелі",                                                         \
      L"Deschide un document în panoul din stânga",                                                \
      L"Abrir documento no painel esquerdo",                                                       \
      L"Άνοιγμα εγγράφου στο αριστερό πλαίσιο",                                                    \
      L"Abrir documento en el panel izquierdo",                                                    \
      L"Otwórz dokument w lewym panelu",                                                           \
      L"Document openen in linkerdeelvenster",                                                     \
      L"Otevřít dokument v levém panelu",                                                          \
      L"Öppna dokument i vänster panel")                                                           \
    X(OpenDlgTitleRight, L"Open document in right pane",                                           \
      L"Apri documento nel pannello destro", L"Dokument im rechten Bereich öffnen",                \
      L"Ouvrir un document dans le panneau droit",                                                 \
      L"Dokumentum megnyitása a jobb panelen",                                                     \
      L"Відкрити документ у правій панелі",                                                        \
      L"Deschide un document în panoul din dreapta",                                               \
      L"Abrir documento no painel direito",                                                        \
      L"Άνοιγμα εγγράφου στο δεξιό πλαίσιο",                                                       \
      L"Abrir documento en el panel derecho",                                                      \
      L"Otwórz dokument w prawym panelu",                                                          \
      L"Document openen in rechterdeelvenster",                                                    \
      L"Otevřít dokument v pravém panelu",                                                         \
      L"Öppna dokument i höger panel")                                                             \
    X(OpenDlgTitleCenter, L"Open document in centre pane",                                         \
      L"Apri documento nel pannello centrale",                                                     \
      L"Dokument im mittleren Bereich öffnen",                                                     \
      L"Ouvrir un document dans le panneau central",                                               \
      L"Dokumentum megnyitása a középső panelen",                                                  \
      L"Відкрити документ у центральній панелі",                                                   \
      L"Deschide un document în panoul central",                                                   \
      L"Abrir documento no painel central",                                                        \
      L"Άνοιγμα εγγράφου στο κεντρικό πλαίσιο",                                                    \
      L"Abrir documento en el panel central",                                                      \
      L"Otwórz dokument w środkowym panelu",                                                       \
      L"Document openen in middelste deelvenster",                                                 \
      L"Otevřít dokument ve středním panelu",                                                      \
      L"Öppna dokument i mittpanelen")                                                             \
    X(OpenDlgFilter, L"PDF documents (*.pdf)\0*.pdf\0All files (*.*)\0*.*\0",                      \
      L"Documenti PDF (*.pdf)\0*.pdf\0Tutti i file (*.*)\0*.*\0",                                  \
      L"PDF-Dokumente (*.pdf)\0*.pdf\0Alle Dateien (*.*)\0*.*\0",                                  \
      L"Documents PDF (*.pdf)\0*.pdf\0Tous les fichiers (*.*)\0*.*\0",                             \
      L"PDF-dokumentumok (*.pdf)\0*.pdf\0Minden fájl (*.*)\0*.*\0",                                \
      L"Документи PDF (*.pdf)\0*.pdf\0Усі файли (*.*)\0*.*\0",                                     \
      L"Documente PDF (*.pdf)\0*.pdf\0Toate fișierele (*.*)\0*.*\0",                               \
      L"Documentos PDF (*.pdf)\0*.pdf\0Todos os ficheiros (*.*)\0*.*\0",                           \
      L"Έγγραφα PDF (*.pdf)\0*.pdf\0Όλα τα αρχεία (*.*)\0*.*\0",                                   \
      L"Documentos PDF (*.pdf)\0*.pdf\0Todos los archivos (*.*)\0*.*\0",                           \
      L"Dokumenty PDF (*.pdf)\0*.pdf\0Wszystkie pliki (*.*)\0*.*\0",                               \
      L"PDF-documenten (*.pdf)\0*.pdf\0Alle bestanden (*.*)\0*.*\0",                               \
      L"Dokumenty PDF (*.pdf)\0*.pdf\0Všechny soubory (*.*)\0*.*\0",                               \
      L"PDF-dokument (*.pdf)\0*.pdf\0Alla filer (*.*)\0*.*\0")                                     \
    /* pane placeholders */                                                                        \
    X(PlaceholderLeft, L"Left pane\nCtrl+O or double-click to open a PDF",                         \
      L"Pannello sinistro\nCtrl+O o doppio click per aprire un PDF",                               \
      L"Linker Bereich\nStrg+O oder Doppelklick, um ein PDF zu öffnen",                            \
      L"Panneau gauche\nCtrl+O ou double-clic pour ouvrir un PDF",                                 \
      L"Bal panel\nCtrl+O vagy dupla kattintás PDF megnyitásához",                                 \
      L"Ліва панель\nCtrl+O або подвійне клацання, щоб відкрити PDF",                              \
      L"Panoul din stânga\nCtrl+O sau dublu clic pentru a deschide un PDF",                        \
      L"Painel esquerdo\nCtrl+O ou duplo clique para abrir um PDF",                                \
      L"Αριστερό πλαίσιο\nCtrl+O ή διπλό κλικ για άνοιγμα PDF",                                    \
      L"Panel izquierdo\nCtrl+O o doble clic para abrir un PDF",                                   \
      L"Lewy panel\nCtrl+O lub dwukrotne kliknięcie, aby otworzyć PDF",                            \
      L"Linkerdeelvenster\nCtrl+O of dubbelklik om een PDF te openen",                             \
      L"Levý panel\nCtrl+O nebo dvojklik pro otevření PDF",                                        \
      L"Vänster panel\nCtrl+O eller dubbelklicka för att öppna en PDF")                            \
    X(PlaceholderRight, L"Right pane\nCtrl+Shift+O or double-click to open a PDF",                 \
      L"Pannello destro\nCtrl+Shift+O o doppio click per aprire un PDF",                           \
      L"Rechter Bereich\nStrg+Umschalt+O oder Doppelklick, um ein PDF zu öffnen",                  \
      L"Panneau droit\nCtrl+Maj+O ou double-clic pour ouvrir un PDF",                              \
      L"Jobb panel\nCtrl+Shift+O vagy dupla kattintás PDF megnyitásához",                          \
      L"Права панель\nCtrl+Shift+O або подвійне клацання, щоб відкрити PDF",                       \
      L"Panoul din dreapta\nCtrl+Shift+O sau dublu clic pentru a deschide un PDF",                 \
      L"Painel direito\nCtrl+Shift+O ou duplo clique para abrir um PDF",                           \
      L"Δεξιό πλαίσιο\nCtrl+Shift+O ή διπλό κλικ για άνοιγμα PDF",                                 \
      L"Panel derecho\nCtrl+Shift+O o doble clic para abrir un PDF",                               \
      L"Prawy panel\nCtrl+Shift+O lub dwukrotne kliknięcie, aby otworzyć PDF",                     \
      L"Rechterdeelvenster\nCtrl+Shift+O of dubbelklik om een PDF te openen",                      \
      L"Pravý panel\nCtrl+Shift+O nebo dvojklik pro otevření PDF",                                 \
      L"Höger panel\nCtrl+Shift+O eller dubbelklicka för att öppna en PDF")                        \
    X(PlaceholderCenter, L"Centre pane\nCtrl+Shift+M or double-click to open a PDF",               \
      L"Pannello centrale\nCtrl+Shift+M o doppio click per aprire un PDF",                         \
      L"Mittlerer Bereich\nStrg+Umschalt+M oder Doppelklick, um ein PDF zu öffnen",                \
      L"Panneau central\nCtrl+Maj+M ou double-clic pour ouvrir un PDF",                            \
      L"Középső panel\nCtrl+Shift+M vagy dupla kattintás PDF megnyitásához",                       \
      L"Центральна панель\nCtrl+Shift+M або подвійне клацання, щоб відкрити PDF",                  \
      L"Panoul central\nCtrl+Shift+M sau dublu clic pentru a deschide un PDF",                     \
      L"Painel central\nCtrl+Shift+M ou duplo clique para abrir um PDF",                           \
      L"Κεντρικό πλαίσιο\nCtrl+Shift+M ή διπλό κλικ για άνοιγμα PDF",                              \
      L"Panel central\nCtrl+Shift+M o doble clic para abrir un PDF",                               \
      L"Środkowy panel\nCtrl+Shift+M lub dwukrotne kliknięcie, aby otworzyć PDF",                  \
      L"Middelste deelvenster\nCtrl+Shift+M of dubbelklik om een PDF te openen",                   \
      L"Střední panel\nCtrl+Shift+M nebo dvojklik pro otevření PDF",                               \
      L"Mittpanel\nCtrl+Shift+M eller dubbelklicka för att öppna en PDF")                          \
    X(PaneOpening, L"Opening", L"Apertura di", L"Öffnen von", L"Ouverture de",                     \
      L"Megnyitás:", L"Відкриття", L"Se deschide", L"A abrir", L"Άνοιγμα:", L"Abriendo",           \
      L"Otwieranie:", L"Openen van", L"Otevírání:", L"Öppnar")                                     \
    X(PaneOpenFailed, L"Could not open", L"Impossibile aprire", L"Fehler beim Öffnen von",         \
      L"Impossible d'ouvrir", L"Nem sikerült megnyitni:", L"Не вдалося відкрити",                  \
      L"Nu s-a putut deschide", L"Não foi possível abrir",                                         \
      L"Δεν ήταν δυνατό το άνοιγμα:", L"No se pudo abrir", L"Nie można otworzyć:",                 \
      L"Kan niet openen:", L"Nelze otevřít:", L"Det gick inte att öppna:")                         \
    X(PaneEmptyDoc, L"(empty document)", L"(documento vuoto)", L"(leeres Dokument)",               \
      L"(document vide)", L"(üres dokumentum)", L"(порожній документ)", L"(document gol)",         \
      L"(documento vazio)", L"(κενό έγγραφο)", L"(documento vacío)", L"(pusty dokument)",          \
      L"(leeg document)", L"(prázdný dokument)", L"(tomt dokument)")                               \
    X(DeviceLostError, L"The graphics device could not be restored.",                              \
      L"Impossibile ripristinare il dispositivo grafico.",                                         \
      L"Das Grafikgerät konnte nicht wiederhergestellt werden.",                                   \
      L"Le périphérique graphique n'a pas pu être restauré.",                                      \
      L"A grafikus eszközt nem sikerült helyreállítani.",                                          \
      L"Не вдалося відновити графічний пристрій.",                                                 \
      L"Dispozitivul grafic nu a putut fi restaurat.",                                             \
      L"Não foi possível restaurar o dispositivo gráfico.",                                        \
      L"Δεν ήταν δυνατή η επαναφορά της συσκευής γραφικών.",                                       \
      L"No se pudo restaurar el dispositivo gráfico.",                                             \
      L"Nie można przywrócić urządzenia graficznego.",                                             \
      L"Het grafische apparaat kon niet worden hersteld.",                                         \
      L"Grafické zařízení se nepodařilo obnovit.",                                                 \
      L"Grafikenheten kunde inte återställas.")                                                    \
    /* options dialog */                                                                           \
    X(OptTitle, L"Options", L"Opzioni", L"Optionen", L"Options", L"Beállítások",                   \
      L"Параметри", L"Opțiuni", L"Opções", L"Επιλογές", L"Opciones", L"Opcje", L"Opties",          \
      L"Možnosti", L"Alternativ")                                                                  \
    X(OptRestoreSession, L"Reopen the last session at startup",                                    \
      L"Riapri l'ultima sessione all'avvio",                                                       \
      L"Letzte Sitzung beim Start wiederherstellen",                                               \
      L"Rouvrir la dernière session au démarrage",                                                 \
      L"Az utolsó munkamenet visszaállítása induláskor",                                           \
      L"Відновлювати останній сеанс під час запуску",                                              \
      L"Redeschide ultima sesiune la pornire",                                                     \
      L"Reabrir a última sessão ao iniciar",                                                       \
      L"Επαναφορά της τελευταίας περιόδου κατά την εκκίνηση",                                      \
      L"Reabrir la última sesión al iniciar",                                                      \
      L"Otwieraj ostatnią sesję przy uruchomieniu",                                                \
      L"Laatste sessie opnieuw openen bij het starten",                                            \
      L"Při spuštění znovu otevřít poslední relaci",                                               \
      L"Öppna den senaste sessionen vid start")                                                    \
    /* States the BEHAVIOUR rather than naming the mode ("single instance"): the                   \
       label sits next to the startup one above, and every column has to fit one                   \
       246-DLU line */                                                                             \
    X(OptSingleInstance, L"Starting the program again reuses the open window",                     \
      L"Un nuovo avvio riusa la finestra già aperta",                                              \
      L"Erneuter Start nutzt das bereits offene Fenster",                                          \
      L"Un nouveau lancement réutilise la fenêtre ouverte",                                        \
      L"Az újbóli indítás a megnyitott ablakot használja",                                         \
      L"Новий запуск використовує вже відкрите вікно",                                             \
      L"O nouă pornire reutilizează fereastra deschisă",                                           \
      L"Iniciar de novo reutiliza a janela aberta",                                                \
      L"Νέα εκκίνηση: χρήση του ήδη ανοικτού παραθύρου",                                           \
      L"Iniciar de nuevo reutiliza la ventana abierta",                                            \
      L"Ponowne uruchomienie używa otwartego okna",                                                \
      L"Opnieuw starten hergebruikt het open venster",                                             \
      L"Opětovné spuštění použije otevřené okno",                                                  \
      L"En ny start återanvänder det öppna fönstret")                                              \
    X(OptDefaultsGroup, L"Defaults for new documents", L"Predefiniti per i nuovi documenti",       \
      L"Standardwerte für neue Dokumente",                                                         \
      L"Valeurs par défaut pour les nouveaux documents",                                           \
      L"Alapértelmezések új dokumentumokhoz",                                                      \
      L"Типові значення для нових документів",                                                     \
      L"Valori implicite pentru documente noi",                                                    \
      L"Predefinições para novos documentos",                                                      \
      L"Προεπιλογές για νέα έγγραφα",                                                              \
      L"Valores predeterminados para documentos nuevos",                                           \
      L"Ustawienia domyślne dla nowych dokumentów",                                                \
      L"Standaardwaarden voor nieuwe documenten",                                                  \
      L"Výchozí hodnoty pro nové dokumenty",                                                       \
      L"Standardvärden för nya dokument")                                                          \
    X(OptDefPanes, L"Panes:", L"Pannelli:", L"Bereiche:", L"Panneaux :", L"Panelek:",              \
      L"Панелі:", L"Panouri:", L"Painéis:", L"Πλαίσια:", L"Paneles:", L"Panele:",                  \
      L"Deelvensters:", L"Panely:", L"Paneler:")                                                   \
    /* shared with the toolbar pane-count buttons' tooltips: same two phrases,                     \
       and one copy is what keeps them from drifting apart in 14 languages */                      \
    X(PanesTwo, L"Two panes", L"Due pannelli", L"Zwei Bereiche", L"Deux panneaux",                 \
      L"Két panel", L"Дві панелі", L"Două panouri", L"Dois painéis", L"Δύο πλαίσια",               \
      L"Dos paneles", L"Dwa panele", L"Twee deelvensters", L"Dva panely", L"Två paneler")          \
    X(PanesThree, L"Three panes", L"Tre pannelli", L"Drei Bereiche", L"Trois panneaux",            \
      L"Három panel", L"Три панелі", L"Trei panouri", L"Três painéis", L"Τρία πλαίσια",            \
      L"Tres paneles", L"Trzy panele", L"Drie deelvensters", L"Tři panely", L"Tre paneler")        \
    X(OptDefScrollMode, L"Scrolling:", L"Scorrimento:", L"Bildlauf:", L"Défilement :",             \
      L"Görgetés:", L"Прокручування:", L"Derulare:", L"Deslocamento:", L"Κύλιση:",                 \
      L"Desplazamiento:", L"Przewijanie:", L"Scrollen:", L"Posouvání:", L"Rullning:")              \
    X(OptDefZoomMode, L"Zoom:", L"Zoom:", L"Zoom:", L"Zoom :", L"Zoom:", L"Масштаб:",              \
      L"Zoom:", L"Zoom:", L"Ζουμ:", L"Zoom:", L"Powiększenie:", L"Zoom:", L"Přiblížení:",          \
      L"Zoom:")                                                                                    \
    X(OptScrollContinuous, L"Continuous scrolling", L"Scorrimento continuo",                       \
      L"Fortlaufender Bildlauf", L"Défilement continu", L"Folyamatos görgetés",                    \
      L"Безперервне прокручування", L"Derulare continuă", L"Deslocamento contínuo",                \
      L"Συνεχής κύλιση", L"Desplazamiento continuo", L"Przewijanie ciągłe",                        \
      L"Doorlopend scrollen", L"Plynulé posouvání", L"Kontinuerlig rullning")                      \
    X(OptScrollPaged, L"Page-by-page", L"Pagina per pagina", L"Seitenweise",                       \
      L"Page par page", L"Oldalankénti görgetés", L"Посторінково", L"Pagină cu pagină",            \
      L"Página a página", L"Σελίδα-σελίδα", L"Página a página", L"Strona po stronie",              \
      L"Pagina per pagina", L"Stránka po stránce", L"Sida för sida")                               \
    X(OptZoomActual, L"Actual size", L"Dimensioni effettive", L"Originalgröße",                    \
      L"Taille réelle", L"Tényleges méret", L"Фактичний розмір", L"Dimensiune reală",              \
      L"Tamanho real", L"Πραγματικό μέγεθος", L"Tamaño real", L"Rzeczywisty rozmiar",              \
      L"Werkelijke grootte", L"Skutečná velikost", L"Verklig storlek")                             \
    X(OptZoomFitWidth, L"Fit width", L"Adatta larghezza", L"An Breite anpassen",                   \
      L"Ajuster à la largeur", L"Igazítás szélességhez", L"За шириною",                            \
      L"Potrivire la lățime", L"Ajustar à largura", L"Προσαρμογή στο πλάτος",                      \
      L"Ajustar al ancho", L"Dopasuj do szerokości", L"Aanpassen aan breedte",                     \
      L"Přizpůsobit šířce", L"Anpassa till bredd")                                                 \
    X(OptZoomFitPage, L"Fit page", L"Adatta pagina", L"An Seite anpassen",                         \
      L"Ajuster à la page", L"Igazítás oldalhoz", L"Ціла сторінка",                                \
      L"Potrivire la pagină", L"Ajustar à página", L"Προσαρμογή στη σελίδα",                       \
      L"Ajustar a la página", L"Dopasuj do strony", L"Aanpassen aan pagina",                       \
      L"Přizpůsobit stránce", L"Anpassa till sida")                                                \
    X(OptDefScrollSync, L"Scroll sync on", L"Sync scorrimento attiva",                             \
      L"Bildlauf-Sync aktiv", L"Sync du défilement activée",                                       \
      L"Görgetés-szinkron bekapcsolva", L"Синхронізація прокручування ввімкнена",                  \
      L"Sincronizare derulare activată", L"Sincronização do deslocamento ativada",                 \
      L"Συγχρονισμός κύλισης ενεργός", L"Sincronización del desplazamiento activada",              \
      L"Synchronizacja przewijania włączona", L"Scrollsynchronisatie aan",                         \
      L"Synchronizace posouvání zapnuta", L"Rullningssynk på")                                     \
    X(OptDefZoomSync, L"Zoom sync on", L"Sync zoom attiva", L"Zoom-Sync aktiv",                    \
      L"Sync du zoom activée", L"Zoom-szinkron bekapcsolva",                                       \
      L"Синхронізація масштабу ввімкнена", L"Sincronizare zoom activată",                          \
      L"Sincronização do zoom ativada", L"Συγχρονισμός ζουμ ενεργός",                              \
      L"Sincronización del zoom activada", L"Synchronizacja powiększenia włączona",                \
      L"Zoomsynchronisatie aan", L"Synchronizace přiblížení zapnuta", L"Zoomsynk på")              \
    X(OptSynctexInverse, L"SyncTeX inverse-search command (%f = file, %l = line):",                \
      L"Comando ricerca inversa SyncTeX (%f = file, %l = riga):",                                  \
      L"SyncTeX-Rücksuche-Befehl (%f = Datei, %l = Zeile):",                                       \
      L"Commande de recherche inverse SyncTeX (%f = fichier, %l = ligne) :",                       \
      L"SyncTeX fordított keresés parancsa (%f = fájl, %l = sor):",                                \
      L"Команда зворотного пошуку SyncTeX (%f = файл, %l = рядок):",                               \
      L"Comandă de căutare inversă SyncTeX (%f = fișier, %l = linie):",                            \
      L"Comando de pesquisa inversa SyncTeX (%f = ficheiro, %l = linha):",                         \
      L"Εντολή αντίστροφης αναζήτησης SyncTeX (%f = αρχείο, %l = γραμμή):",                        \
      L"Comando de búsqueda inversa SyncTeX (%f = archivo, %l = línea):",                          \
      L"Polecenie wyszukiwania wstecznego SyncTeX (%f = plik, %l = wiersz):",                      \
      L"SyncTeX-opdracht voor omgekeerd zoeken (%f = bestand, %l = regel):",                       \
      L"Příkaz zpětného vyhledávání SyncTeX (%f = soubor, %l = řádek):",                           \
      L"SyncTeX-kommando för omvänd sökning (%f = fil, %l = rad):")                                \
    X(OptShellIntegration,                                                                         \
      L"Show \"Open left/centre/right in PDF Side Viewer\" in the Explorer menu for PDF files",    \
      L"Mostra \"Apri a sinistra/al centro/a destra in PDF Side Viewer\" nel menu di "             \
      L"Esplora file per i PDF",                                                                   \
      L"„Links/Mitte/Rechts in PDF Side Viewer öffnen“ im Explorer-Menü für PDF-Dateien "          \
      L"anzeigen",                                                                                 \
      L"Afficher « Ouvrir à gauche/au centre/à droite dans PDF Side Viewer » dans le menu de "     \
      L"l'Explorateur pour les PDF",                                                               \
      L"„Megnyitás balra/középre/jobbra a PDF Side Viewerben” megjelenítése az Intéző "            \
      L"menüjében a PDF-ekhez",                                                                    \
      L"Показувати «Відкрити ліворуч/по центру/праворуч у PDF Side Viewer» у меню "                \
      L"Провідника для файлів PDF",                                                                \
      L"Afișează „Deschide la stânga/centru/dreapta în PDF Side Viewer” în meniul Explorer "       \
      L"pentru fișiere PDF",                                                                       \
      L"Mostrar «Abrir à esquerda/ao centro/à direita no PDF Side Viewer» no menu do "             \
      L"Explorador para ficheiros PDF",                                                            \
      L"Εμφάνιση «Άνοιγμα αριστερά/στο κέντρο/δεξιά στο PDF Side Viewer» στο μενού της "           \
      L"Εξερεύνησης για αρχεία PDF",                                                               \
      L"Mostrar «Abrir a la izquierda/en el centro/a la derecha en PDF Side Viewer» en el menú "   \
      L"del Explorador para archivos PDF",                                                         \
      L"Pokaż „Otwórz po lewej/na środku/po prawej w PDF Side Viewer” w menu Eksploratora "        \
      L"dla plików PDF",                                                                           \
      L"\"Links/midden/rechts openen in PDF Side Viewer\" tonen in het Verkenner-menu "            \
      L"voor PDF-bestanden",                                                                       \
      L"Zobrazit „Otevřít vlevo/uprostřed/vpravo v PDF Side Viewer“ v nabídce Průzkumníka "        \
      L"pro soubory PDF",                                                                          \
      L"Visa \"Öppna till vänster/mitten/höger i PDF Side Viewer\" i Utforskaren-menyn "           \
      L"för PDF-filer")                                                                            \
    X(OptFsToolbar, L"Show the toolbar in full screen",                                            \
      L"Mostra la barra degli strumenti a schermo intero",                                         \
      L"Symbolleiste im Vollbild anzeigen",                                                        \
      L"Afficher la barre d'outils en plein écran",                                                \
      L"Eszköztár megjelenítése teljes képernyőn",                                                 \
      L"Показувати панель інструментів у повноекранному режимі",                                   \
      L"Afișează bara de instrumente în ecran complet",                                            \
      L"Mostrar a barra de ferramentas em ecrã inteiro",                                           \
      L"Εμφάνιση της γραμμής εργαλείων σε πλήρη οθόνη",                                            \
      L"Mostrar la barra de herramientas en pantalla completa",                                    \
      L"Pokazuj pasek narzędzi w trybie pełnoekranowym",                                           \
      L"Werkbalk tonen in volledig scherm",                                                        \
      L"Zobrazovat panel nástrojů v celoobrazovkovém režimu",                                      \
      L"Visa verktygsfältet i helskärm")                                                           \
    X(OptFsStatus, L"Show the status bar in full screen",                                          \
      L"Mostra la barra di stato a schermo intero",                                                \
      L"Statusleiste im Vollbild anzeigen",                                                        \
      L"Afficher la barre d'état en plein écran",                                                  \
      L"Állapotsor megjelenítése teljes képernyőn",                                                \
      L"Показувати рядок стану в повноекранному режимі",                                           \
      L"Afișează bara de stare în ecran complet",                                                  \
      L"Mostrar a barra de estado em ecrã inteiro",                                                \
      L"Εμφάνιση της γραμμής κατάστασης σε πλήρη οθόνη",                                           \
      L"Mostrar la barra de estado en pantalla completa",                                          \
      L"Pokazuj pasek stanu w trybie pełnoekranowym",                                              \
      L"Statusbalk tonen in volledig scherm",                                                      \
      L"Zobrazovat stavový řádek v celoobrazovkovém režimu",                                       \
      L"Visa statusfältet i helskärm")                                                             \
    X(OptShowAnchors, L"Show sync-point anchor marks",                                             \
      L"Mostra le ancore dei punti di sync",                                                       \
      L"Ankermarken der Sync-Punkte anzeigen",                                                     \
      L"Afficher les ancres des points de sync",                                                   \
      L"Szinkronpont-horgonyok megjelenítése",                                                     \
      L"Показувати якорі точок синхронізації",                                                     \
      L"Afișează ancorele punctelor de sincronizare",                                              \
      L"Mostrar as âncoras dos pontos de sincronização",                                           \
      L"Εμφάνιση αγκυρών σημείων συγχρονισμού",                                                    \
      L"Mostrar las anclas de los puntos de sincronización",                                       \
      L"Pokazuj kotwice punktów synchronizacji",                                                   \
      L"Ankermarkeringen van synchronisatiepunten tonen",                                          \
      L"Zobrazovat kotvy synchronizačních bodů",                                                   \
      L"Visa synkpunkternas ankarmarkeringar")                                                     \
    X(OptShowTicks, L"Show sync-point ticks along the scrollbar",                                  \
      L"Mostra i tick dei punti di sync lungo la barra",                                           \
      L"Sync-Punkt-Markierungen an der Bildlaufleiste anzeigen",                                   \
      L"Afficher les repères des points de sync le long de la barre",                              \
      L"Szinkronpont-jelölések a görgetősáv mentén",                                               \
      L"Показувати позначки точок синхронізації на смузі прокручування",                           \
      L"Afișează reperele punctelor de sincronizare pe bara de derulare",                          \
      L"Mostrar as marcas dos pontos de sincronização na barra de deslocamento",                   \
      L"Εμφάνιση ενδείξεων σημείων συγχρονισμού στη γραμμή κύλισης",                               \
      L"Mostrar las marcas de los puntos de sincronización en la barra de desplazamiento",         \
      L"Pokazuj znaczniki punktów synchronizacji na pasku przewijania",                            \
      L"Markeringen van synchronisatiepunten langs de scrollbalk tonen",                           \
      L"Zobrazovat značky synchronizačních bodů na posuvníku",                                     \
      L"Visa synkpunktsmarkeringar längs rullningslisten")                                         \
    X(OptShowHeader, L"Show a header above each pane",                                             \
      L"Mostra un'intestazione sopra ogni pannello",                                               \
      L"Kopfzeile über jedem Bereich anzeigen",                                                    \
      L"Afficher un en-tête au-dessus de chaque panneau",                                          \
      L"Fejléc megjelenítése minden panel felett",                                                 \
      L"Показувати заголовок над кожною панеллю",                                                  \
      L"Afișează un antet deasupra fiecărui panou",                                                \
      L"Mostrar um cabeçalho acima de cada painel",                                                \
      L"Εμφάνιση κεφαλίδας πάνω από κάθε πλαίσιο",                                                 \
      L"Mostrar un encabezado sobre cada panel",                                                   \
      L"Pokazuj nagłówek nad każdym panelem",                                                      \
      L"Koptekst boven elk deelvenster tonen",                                                     \
      L"Zobrazovat záhlaví nad každým panelem",                                                    \
      L"Visa en rubrik ovanför varje panel")                                                       \
    X(OptHeaderShowPath, L"Show the full path instead of the file name",                           \
      L"Mostra il percorso completo invece del nome file",                                         \
      L"Vollständigen Pfad statt des Dateinamens anzeigen",                                        \
      L"Afficher le chemin complet au lieu du nom de fichier",                                     \
      L"Teljes elérési út a fájlnév helyett",                                                      \
      L"Показувати повний шлях замість імені файлу",                                               \
      L"Afișează calea completă în locul numelui fișierului",                                      \
      L"Mostrar o caminho completo em vez do nome do ficheiro",                                    \
      L"Εμφάνιση πλήρους διαδρομής αντί του ονόματος αρχείου",                                     \
      L"Mostrar la ruta completa en lugar del nombre de archivo",                                  \
      L"Pokazuj pełną ścieżkę zamiast nazwy pliku",                                                \
      L"Volledig pad tonen in plaats van de bestandsnaam",                                         \
      L"Zobrazovat úplnou cestu místo názvu souboru",                                              \
      L"Visa den fullständiga sökvägen i stället för filnamnet")                                   \
    X(OptWheelLines, L"Wheel scroll lines (0 = system):",                                          \
      L"Righe per scatto della rotellina (0 = sistema):",                                          \
      L"Zeilen pro Mausrad-Raste (0 = System):",                                                   \
      L"Lignes par cran de molette (0 = système) :",                                               \
      L"Sorok görgőkattanásonként (0 = rendszer):",                                                \
      L"Рядків за крок коліщатка (0 = системне):",                                                 \
      L"Linii per pas de rotiță (0 = sistem):",                                                    \
      L"Linhas por passo da roda (0 = sistema):",                                                  \
      L"Γραμμές ανά βήμα του τροχού (0 = σύστημα):",                                               \
      L"Líneas por paso de la rueda (0 = sistema):",                                               \
      L"Wiersze na skok kółka (0 = systemowe):",                                                   \
      L"Regels per muiswielstap (0 = systeem):",                                                   \
      L"Řádků na krok kolečka (0 = systém):",                                                      \
      L"Rader per hjulsteg (0 = system):")                                                         \
    /* button text must stay within ~130 DLU (MainWindow.cpp Options layout) */                    \
    /* "lists", not "files and pairs": the second list holds sessions now */                       \
    X(OptClearRecent, L"Clear the recent lists", L"Svuota gli elenchi recenti",                    \
      L"Zuletzt verwendete Listen leeren",                                                         \
      L"Vider les listes récentes",                                                                \
      L"Legutóbbi listák törlése",                                                                 \
      L"Очистити списки останніх",                                                                 \
      L"Golește listele recente",                                                                  \
      L"Limpar as listas recentes",                                                                \
      L"Εκκαθάριση πρόσφατων λιστών",                                                              \
      L"Borrar las listas recientes",                                                              \
      L"Wyczyść listy ostatnich",                                                                  \
      L"Recente lijsten wissen",                                                                   \
      L"Vymazat nedávné seznamy",                                                                  \
      L"Rensa senaste-listorna")                                                                   \
    /* explorer context-menu verbs (written to the registry at registration) */                    \
    X(VerbOpenLeft, L"Open left in PDF Side Viewer", L"Apri a sinistra in PDF Side Viewer",        \
      L"Links in PDF Side Viewer öffnen", L"Ouvrir à gauche dans PDF Side Viewer",                 \
      L"Megnyitás balra a PDF Side Viewerben", L"Відкрити ліворуч у PDF Side Viewer",              \
      L"Deschide la stânga în PDF Side Viewer", L"Abrir à esquerda no PDF Side Viewer",            \
      L"Άνοιγμα αριστερά στο PDF Side Viewer",                                                     \
      L"Abrir a la izquierda en PDF Side Viewer", L"Otwórz po lewej w PDF Side Viewer",            \
      L"Links openen in PDF Side Viewer", L"Otevřít vlevo v PDF Side Viewer",                      \
      L"Öppna till vänster i PDF Side Viewer")                                                     \
    X(VerbOpenRight, L"Open right in PDF Side Viewer", L"Apri a destra in PDF Side Viewer",        \
      L"Rechts in PDF Side Viewer öffnen", L"Ouvrir à droite dans PDF Side Viewer",                \
      L"Megnyitás jobbra a PDF Side Viewerben", L"Відкрити праворуч у PDF Side Viewer",            \
      L"Deschide la dreapta în PDF Side Viewer", L"Abrir à direita no PDF Side Viewer",            \
      L"Άνοιγμα δεξιά στο PDF Side Viewer",                                                        \
      L"Abrir a la derecha en PDF Side Viewer", L"Otwórz po prawej w PDF Side Viewer",             \
      L"Rechts openen in PDF Side Viewer", L"Otevřít vpravo v PDF Side Viewer",                    \
      L"Öppna till höger i PDF Side Viewer")                                                       \
    X(VerbOpenCenter, L"Open centre in PDF Side Viewer", L"Apri al centro in PDF Side Viewer",     \
      L"Mitte in PDF Side Viewer öffnen", L"Ouvrir au centre dans PDF Side Viewer",                \
      L"Megnyitás középre a PDF Side Viewerben", L"Відкрити по центру у PDF Side Viewer",          \
      L"Deschide la centru în PDF Side Viewer", L"Abrir ao centro no PDF Side Viewer",             \
      L"Άνοιγμα στο κέντρο στο PDF Side Viewer",                                                   \
      L"Abrir en el centro en PDF Side Viewer", L"Otwórz na środku w PDF Side Viewer",             \
      L"In het midden openen in PDF Side Viewer", L"Otevřít uprostřed v PDF Side Viewer",          \
      L"Öppna i mitten i PDF Side Viewer")                                                         \
    /* go-to-page dialog + shared dialog buttons */                                                \
    X(GotoTitle, L"Go to Page", L"Vai alla pagina", L"Gehe zu Seite", L"Aller à la page",          \
      L"Ugrás oldalra", L"Перейти до сторінки", L"Salt la pagină", L"Ir para a página",            \
      L"Μετάβαση σε σελίδα", L"Ir a la página", L"Przejdź do strony", L"Ga naar pagina",           \
      L"Přejít na stránku", L"Gå till sida")                                                       \
    X(GotoPrompt, L"Page number or label:", L"Numero di pagina o etichetta:",                      \
      L"Seitenzahl oder Bezeichnung:", L"Numéro de page ou étiquette :",                           \
      L"Oldalszám vagy címke:", L"Номер або мітка сторінки:",                                      \
      L"Număr de pagină sau etichetă:", L"Número de página ou etiqueta:",                          \
      L"Αριθμός ή ετικέτα σελίδας:", L"Número de página o etiqueta:",                              \
      L"Numer strony lub etykieta:", L"Paginanummer of label:",                                    \
      L"Číslo stránky nebo popisek:", L"Sidnummer eller etikett:")                                 \
    X(DlgOk, L"OK", L"OK", L"OK", L"OK", L"OK", L"OK", L"OK", L"OK", L"OK", L"Aceptar",            \
      L"OK", L"OK", L"OK", L"OK")                                                                  \
    X(DlgCancel, L"Cancel", L"Annulla", L"Abbrechen", L"Annuler", L"Mégse", L"Скасувати",          \
      L"Anulare", L"Cancelar", L"Άκυρο", L"Cancelar", L"Anuluj", L"Annuleren", L"Storno",          \
      L"Avbryt")                                                                                   \
    /* sync points dialog */                                                                       \
    X(SyncPtsDlgTitle, L"Sync Points", L"Punti di sincronizzazione", L"Sync-Punkte",               \
      L"Points de synchronisation", L"Szinkronpontok", L"Точки синхронізації",                     \
      L"Puncte de sincronizare", L"Pontos de sincronização", L"Σημεία συγχρονισμού",               \
      L"Puntos de sincronización", L"Punkty synchronizacji", L"Synchronisatiepunten",              \
      L"Synchronizační body", L"Synkpunkter")                                                      \
    X(SyncPtsColIndex, L"#", L"#", L"#", L"#", L"#", L"#", L"#", L"#", L"#", L"#", L"#",           \
      L"#", L"#", L"#")                                                                            \
    X(SyncPtsColNumbering, L"Numbering", L"Numerazione", L"Nummerierung", L"Numérotation",         \
      L"Számozás", L"Нумерація", L"Numerotare", L"Numeração", L"Αρίθμηση", L"Numeración",          \
      L"Numeracja", L"Nummering", L"Číslování", L"Numrering")                                      \
    X(SyncPtsColPages, L"Pages", L"Pagine", L"Seiten", L"Pages", L"Oldalak", L"Сторінки",          \
      L"Pagini", L"Páginas", L"Σελίδες", L"Páginas", L"Strony", L"Pagina's", L"Stránky",           \
      L"Sidor")                                                                                    \
    X(SyncPtsColOrigin, L"Origin", L"Origine", L"Ursprung", L"Origine", L"Eredet",                 \
      L"Походження", L"Origine", L"Origem", L"Προέλευση", L"Origen", L"Pochodzenie",               \
      L"Herkomst", L"Původ", L"Ursprung")                                                          \
    X(SyncPtsDlgRemove, L"&Remove", L"&Rimuovi", L"&Entfernen", L"&Supprimer",                     \
      L"&Eltávolítás", L"&Видалити", L"&Elimină", L"&Remover", L"&Κατάργηση", L"&Quitar",          \
      L"&Usuń", L"&Verwijderen", L"&Odebrat", L"&Ta bort")                                         \
    X(SyncPtsDlgClear, L"Clear &All", L"Rimuovi &tutti", L"&Alle entfernen",                       \
      L"&Tout supprimer", L"Összes &törlése", L"Видалити &всі", L"Șterge &tot",                    \
      L"Limpar &tudo", L"Κατάργηση ό&λων", L"Quitar &todo", L"Usuń &wszystkie",                    \
      L"A&lles verwijderen", L"Odebrat &vše", L"Ta bort &alla")                                    \
    X(DlgClose, L"Close", L"Chiudi", L"Schließen", L"Fermer", L"Bezárás", L"Закрити",              \
      L"Închidere", L"Fechar", L"Κλείσιμο", L"Cerrar", L"Zamknij", L"Sluiten", L"Zavřít",          \
      L"Stäng")                                                                                    \
    X(SyncPtOriginAuto, L"auto", L"auto", L"automatisch", L"auto", L"automatikus", L"авто",        \
      L"automat", L"automático", L"αυτόματο", L"automático", L"automatyczny",                      \
      L"automatisch", L"automatický", L"automatisk")                                               \
    X(SyncPtOriginManual, L"manual", L"manuale", L"manuell", L"manuel", L"kézi", L"вручну",        \
      L"manual", L"manual", L"χειροκίνητο", L"manual", L"ręczny", L"handmatig", L"ruční",          \
      L"manuell")                                                                                  \
    /* about box */                                                                                \
    X(AboutTitle, L"About PDF Side Viewer", L"Informazioni su PDF Side Viewer",                    \
      L"Über PDF Side Viewer", L"À propos de PDF Side Viewer",                                     \
      L"A PDF Side Viewer névjegye", L"Про PDF Side Viewer",                                       \
      L"Despre PDF Side Viewer", L"Acerca do PDF Side Viewer",                                     \
      L"Πληροφορίες για το PDF Side Viewer", L"Acerca de PDF Side Viewer",                         \
      L"Informacje o PDF Side Viewer", L"Info over PDF Side Viewer",                               \
      L"O aplikaci PDF Side Viewer", L"Om PDF Side Viewer")                                        \
    X(AboutBody,                                                                                   \
      L"Two or three PDFs side by side with synchronised scrolling.\n\n"                           \
      L"(c) 2026 Lorenzo Novara - GPLv3\nPDF rendering: MuPDF (AGPLv3) by Artifex Software",       \
      L"Due o tre PDF affiancati con scorrimento sincronizzato.\n\n"                               \
      L"(c) 2026 Lorenzo Novara - GPLv3\nRendering PDF: MuPDF (AGPLv3) di Artifex Software",       \
      L"Zwei oder drei PDFs nebeneinander mit synchronisiertem Bildlauf.\n\n"                      \
      L"(c) 2026 Lorenzo Novara - GPLv3\nPDF-Rendering: MuPDF (AGPLv3) von Artifex Software",      \
      L"Deux ou trois PDF côte à côte avec défilement synchronisé.\n\n"                            \
      L"(c) 2026 Lorenzo Novara - GPLv3\nRendu PDF : MuPDF (AGPLv3) par Artifex Software",         \
      L"Két vagy három PDF egymás mellett, szinkronizált görgetéssel.\n\n"                         \
      L"(c) 2026 Lorenzo Novara - GPLv3\nPDF-megjelenítés: MuPDF (AGPLv3), Artifex Software",      \
      L"Два або три PDF поруч із синхронізованим прокручуванням.\n\n"                              \
      L"(c) 2026 Lorenzo Novara - GPLv3\nВідтворення PDF: MuPDF (AGPLv3) від Artifex Software",    \
      L"Două sau trei PDF-uri alăturate cu derulare sincronizată.\n\n"                             \
      L"(c) 2026 Lorenzo Novara - GPLv3\nRedare PDF: MuPDF (AGPLv3) de Artifex Software",          \
      L"Dois ou três PDFs lado a lado com deslocamento sincronizado.\n\n"                          \
      L"(c) 2026 Lorenzo Novara - GPLv3\nRenderização de PDF: MuPDF (AGPLv3) da Artifex Software", \
      L"Δύο ή τρία PDF δίπλα-δίπλα με συγχρονισμένη κύλιση.\n\n"                                   \
      L"(c) 2026 Lorenzo Novara - GPLv3\nΑπόδοση PDF: MuPDF (AGPLv3) από την Artifex Software",    \
      L"Dos o tres PDF lado a lado con desplazamiento sincronizado.\n\n"                           \
      L"(c) 2026 Lorenzo Novara - GPLv3\nRepresentación de PDF: MuPDF (AGPLv3) de "                \
      L"Artifex Software",                                                                         \
      L"Dwa lub trzy PDF-y obok siebie z synchronizowanym przewijaniem.\n\n"                       \
      L"(c) 2026 Lorenzo Novara - GPLv3\nRenderowanie PDF: MuPDF (AGPLv3) od Artifex Software",    \
      L"Twee of drie PDF's naast elkaar met gesynchroniseerd scrollen.\n\n"                        \
      L"(c) 2026 Lorenzo Novara - GPLv3\nPDF-weergave: MuPDF (AGPLv3) van Artifex Software",       \
      L"Dva nebo tři dokumenty PDF vedle sebe se synchronizovaným posouváním.\n\n"                 \
      L"(c) 2026 Lorenzo Novara - GPLv3\nVykreslování PDF: MuPDF (AGPLv3) od Artifex Software",    \
      L"Två eller tre PDF-filer sida vid sida med synkroniserad rullning.\n\n"                     \
      L"(c) 2026 Lorenzo Novara - GPLv3\nPDF-rendering: MuPDF (AGPLv3) av Artifex Software")

// Order = the per-language table order in Strings.cpp = the persisted-code
// order ("en","it","de","fr","hu","uk","ro","pt","el","es","pl","nl","cs",
// "sv") = the language ID order (IDC_LANG_ENGLISH + i, MainWindow.h). Append
// only. The language menu DISPLAYS the items alphabetically by native name
// instead: position there is free because check and dispatch go MF_BYCOMMAND.
enum class Lang {
    English = 0,
    Italian = 1,
    German = 2,
    French = 3,
    Hungarian = 4,
    Ukrainian = 5,
    Romanian = 6,
    Portuguese = 7,
    Greek = 8,
    Spanish = 9,
    Polish = 10,
    Dutch = 11,
    Czech = 12,
    Swedish = 13,
};
constexpr int kLangCount = 14;

enum class StrId : size_t {
#define PSV_AS_ENUM(id, en, it, de, fr, hu, uk, ro, pt, el, es, pl, nl, cs, sv) id,
    PSV_STRING_LIST(PSV_AS_ENUM)
#undef PSV_AS_ENUM
        Count,
};

// UI-thread only (like all UI state): panes and frame read strings while
// painting and building menus; workers never touch them.
void SetUiLanguage(Lang lang);
Lang UiLanguage();
PCWSTR Str(StrId id);

// Two-letter codes persisted in settings.ini (kCodes in Strings.cpp, Lang
// order); anything unknown falls back to English.
Lang LangFromCode(const std::wstring& code);
PCWSTR LangCode(Lang lang);
