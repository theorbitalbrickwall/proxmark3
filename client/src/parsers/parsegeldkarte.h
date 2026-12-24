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
// GeldKarte / girogo e-purse parser
//
// EF_ID and EF_BETRAG as in GnuPG scd/app-geldkarte.c, issuer record and logs as
// in libchipcard geldkarte.xml. SFI 19, 1C, 1D and the fallback payment layout are
// from a vendor app. Not confirmed on a real card.
//-----------------------------------------------------------------------------

#ifndef PARSEGELDKARTE_H__
#define PARSEGELDKARTE_H__

#include "common.h"

#define GELDKARTE_REC_MAX       64
#define GELDKARTE_LOADS         3
#define GELDKARTE_PAYMENTS      15

typedef struct {
    uint8_t len;                // 0 when not read
    uint8_t data[GELDKARTE_REC_MAX];
} geldkarte_record_t;

typedef struct {
    geldkarte_record_t id;      // SFI 17, EF_ID
    geldkarte_record_t amounts; // SFI 18, EF_BETRAG
    geldkarte_record_t issuer;  // SFI 19
    geldkarte_record_t loads[GELDKARTE_LOADS];          // SFI 1C
    geldkarte_record_t payments[GELDKARTE_PAYMENTS];    // SFI 1D
} geldkarte_card_t;

bool is_valid_geldkarte_card(const geldkarte_card_t *card);
int geldkarte_parser_parse(const geldkarte_card_t *card);
int geldkarte_selftest(void);

#endif
