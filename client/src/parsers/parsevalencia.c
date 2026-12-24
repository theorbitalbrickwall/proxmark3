//-----------------------------------------------------------------------------
// Copyright (C) Proxmark3 contributors. See AUTHORS.md for details.
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// See LICENSE.txt for the text of the license.
//-----------------------------------------------------------------------------
// Metro Valencia parser for MIFARE Classic dumps, names the card only
//
// Not from a public spec, seen in a vendor app. Not confirmed on a real card.
//-----------------------------------------------------------------------------

#include "parsevalencia.h"

#include "ui.h"                 // PrintAndLogEx
#include "parserenfe.h"         // renfe_keyset
#include "parsetransitmfc.h"

#define VALENCIA_S0_KEY_A       0xA8844B0BCA06

transit_id_t valencia_identify(const transit_mfc_info_t *info) {
    if (info->found[0][TRANSIT_MFC_KEY_A] == false || info->key[0][TRANSIT_MFC_KEY_A] != VALENCIA_S0_KEY_A) {
        return TRANSIT_ID_NONE;
    }
    return transit_mfc_keyset_match_info(&renfe_keyset, info) ? TRANSIT_ID_NONE : TRANSIT_ID_POSSIBLE;
}

bool is_valid_valencia_card(const uint8_t *dump, size_t dumplen) {
    return (transit_mfc_key(dump, dumplen, 0, false) == VALENCIA_S0_KEY_A) &&
           (transit_mfc_keyset_match_dump(&renfe_keyset, dump, dumplen) == false);
}

int valencia_parser_parse(const uint8_t *dump, size_t dumplen) {
    if (is_valid_valencia_card(dump, dumplen) == false) {
        return PM3_EINVARG;
    }
    transit_print_header("Metro Valencia (experimental)");
    transit_print_kv("Card", _YELLOW_("possibly Metro Valencia") ", from the sector 0 key only");
    return PM3_SUCCESS;
}

// Synthetic dump, not from a real card
int valencia_selftest(void) {
    PrintAndLogEx(INFO, "");
    PrintAndLogEx(INFO, "Testing Metro Valencia decode");

    uint8_t dump[1024] = {0};
    bool ok = transit_check("blank not detected", is_valid_valencia_card(dump, sizeof(dump)), 0);

    transit_mfc_set_key(dump, sizeof(dump), 0, false, VALENCIA_S0_KEY_A);
    ok &= transit_check("detected", is_valid_valencia_card(dump, sizeof(dump)), 1);
    ok &= transit_mfc_check_identify("identify", dump, sizeof(dump), "Metro Valencia", TRANSIT_ID_POSSIBLE);
    ok &= transit_check("parse", valencia_parser_parse(dump, sizeof(dump)), PM3_SUCCESS);

    // RENFE Suma 10 adds its own sector 1 key
    transit_mfc_set_key(dump, sizeof(dump), 1, false, renfe_keyset.keys[1].key);
    ok &= transit_check("RENFE not detected", is_valid_valencia_card(dump, sizeof(dump)), 0);
    ok &= transit_mfc_check_identify("RENFE not identified", dump, sizeof(dump), "Metro Valencia", TRANSIT_ID_NONE);
    ok &= transit_check("empty dump", is_valid_valencia_card(NULL, 0), 0);
    return transit_selftest_result("Metro Valencia", ok);
}
