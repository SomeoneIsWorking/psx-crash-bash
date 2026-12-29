#include "save/save_words.h"

#include "save/guest_text.h"
#include "title/guest.h"

#include <array>

namespace crashbash::save {
namespace {

// In the game's text "\r" and two digits is a line feed of that many half units, and \374 \375 \376 \377 are the
// Cross, Circle, Triangle and Square glyphs.
constexpr std::array kBootWords{
    Rewording{guest::kTextCupLocked,
              "INSERT A MEMORY CARD\nWITH CRASH BASH DATA\nTO CHECK FOR \nUNLOCKED LEVELS",
              "WIN ITS FOUR TROPHIES\nIN ADVENTURE MODE\nAND SAVE TO\nUNLOCK THIS CUP"},
    // The line over the button prompts, which say the same; its height goes to the dates (layOutSaveScreens).
    Rewording{0x800AE68Cu, "SELECT A GAME SAVE", ""},
    Rewording{0x800AE6A0u, "SELECT GAME TO LOAD", ""},
    Rewording{0x800AE6B4u, "\nCHECKING MEMORY CARD\nIN MEMORY CARD SLOT 1\nPLEASE WAIT", ""},
    // LOAD GAME's screen shows this one for a damaged save file; psxport's card is always formatted.
    Rewording{guest::kTextSavesDamaged,
              "WARNING\r30MEMORY CARD IS UNFORMATTED\nINSERT FORMATTED MEMORY CARD\nINTO MEMORY CARD SLOT 1\n\r35PRESS "
              "\376 BUTTON TO EXIT",
              "WARNING\r30THE SAVED GAMES\nARE DAMAGED\n\r35PRESS \376 BUTTON TO EXIT"},
    Rewording{guest::kTextNoSavedGames,
              "WARNING\r25THERE IS NO CRASH BASH\nDATA ON THIS MEMORY CARD\nPLEASE INSERT ANOTHER\nMEMORY "
              "CARD\n\nPRESS \376 BUTTON TO EXIT",
              "\r30NO SAVED GAMES\n\r35PRESS \376 BUTTON TO EXIT"},
    Rewording{0x800AE7E0u,
              "WARNING\r30THERE IS NO MEMORY CARD\nIN MEMORY CARD SLOT 1\nPLEASE INSERT A MEMORY CARD\n\r35PRESS \376 "
              "BUTTON TO EXIT",
              "WARNING\r30THE SAVED GAMES\nCANNOT BE READ\n\r35PRESS \376 BUTTON TO EXIT"},
    Rewording{0x800AE850u,
              "WARNING\r25MEMORY CARD IS UNFORMATTED\nDO YOU WANT TO FORMAT ?\r25PRESS \377 BUTTON TO FORMAT\nPRESS "
              "\376 BUTTON TO EXIT\nWITHOUT FORMATTING",
              "WARNING\r25THE SAVED GAMES\nCANNOT BE READ\r25PRESS \377 TO REPLACE THEM\nPRESS \376 BUTTON TO "
              "EXIT\nWITHOUT SAVING"},
    Rewording{0x800AE8E0u,
              "WARNING\r20THE MEMORY CARD IN MEMORY\r16CARD SLOT 1 HAS\r16INSUFFICIENT SPACE\r20PLEASE INSERT A MEMORY "
              "CARD\r16CONTAINING AT LEAST\r161 FREE BLOCK\r20PRESS \376 BUTTON TO EXIT",
              "WARNING\r30THERE IS NO ROOM\nFOR A NEW SAVE\n\r35PRESS \376 BUTTON TO EXIT"},
    Rewording{0x800AE988u,
              "WARNING\r30THERE IS NO MEMORY CARD\nIN MEMORY CARD SLOT 1\nPLEASE INSERT A MEMORY CARD\r30PRESS \376 "
              "BUTTON TO\nEXIT WITHOUT SAVING",
              "WARNING\r30THE SAVED GAMES\nCANNOT BE READ\r30PRESS \376 BUTTON TO\nEXIT WITHOUT SAVING"},
    Rewording{0x800AEA04u, "\r08SAVING\n\nPLEASE DO NOT REMOVE\nTHE MEMORY CARD", "\r08SAVING"},
    Rewording{0x800AEA34u, "\r08SAVE COMPLETED\n\nPRESS \374 BUTTON\nTO CONTINUE", "\r08GAME SAVED"},
    // Retail names Triangle here and answers to Cross.
    Rewording{0x800AEA64u, "\nSAVE FAILED\n\nPRESS \376 BUTTON TO EXIT", "\nCOULD NOT SAVE\n\nPRESS \374 TO GO BACK"},
    Rewording{0x800AEA8Cu, "\r08FORMATTING\n\nPLEASE DO NOT REMOVE\nTHE MEMORY CARD\n", "\r08SAVING"},
    Rewording{0x800AEB1Cu,
              "WARNING\nTHE MEMORY CARD IN\nMEMORY CARD SLOT 1\nIS CORRUPT. PLEASE INSERT\nANOTHER MEMORY CARD\nPRESS "
              "\376 BUTTON TO EXIT\nWITHOUT SAVING",
              "WARNING\nTHE SAVED GAMES\nARE DAMAGED\n\nPRESS \377 TO REPLACE THEM\nPRESS \376 BUTTON TO EXIT\nWITHOUT "
              "SAVING"},
};
static_assert(rewordingsFit(kBootWords));

// UpdateCardMessage's other answers for a locked cup: checking, press to unlock, nothing more to unlock.
constexpr std::array kBootTables{
    Redirection{0x8009EA6Cu, guest::kTextCupLocked},
    Redirection{0x8009EA64u, guest::kTextCupLocked},
    Redirection{0x8009EA70u, guest::kTextCupLocked},
};

constexpr std::array kMenuWords{
    Rewording{guest::kTextLevelLocked,
              "INSERT MEMORY CARD\nWITH CRASH BASH DATA\nTO CHECK FOR\nUNLOCKED LEVELS",
              "WIN ITS TROPHY IN\nADVENTURE MODE\nAND SAVE TO\nUNLOCK IT"},
    Rewording{guest::kTextCheckCardForSave, "PRESS \377 TO\nCHECK MEMORY CARD\nFOR SAVED GAME", ""},
};
static_assert(rewordingsFit(kMenuWords));

// LevelSelectInput's other answers for a locked level, in the same order.
constexpr std::array kMenuTables{
    Redirection{0x800BA660u, guest::kTextLevelLocked},
    Redirection{0x800BA154u, guest::kTextLevelLocked},
    Redirection{0x800BA158u, guest::kTextLevelLocked},
};

} // namespace

void rewordBoot(Core &core) {
  rewordTexts(core, kBootWords);
  redirectTexts(core, kBootTables);
}

void rewordMenu(Core &core) {
  rewordTexts(core, kMenuWords);
  redirectTexts(core, kMenuTables);
}

} // namespace crashbash::save
