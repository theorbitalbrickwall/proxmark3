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

#ifndef PARSEVALENCIA_H__
#define PARSEVALENCIA_H__

#include "common.h"
#include "parsetransit.h"       // transit_mfc_keyset_t

// Weak evidence, RENFE Suma 10 uses the same sector 0 key A
transit_id_t valencia_identify(const transit_mfc_info_t *info);
bool is_valid_valencia_card(const uint8_t *dump, size_t dumplen);
int valencia_parser_parse(const uint8_t *dump, size_t dumplen);
int valencia_selftest(void);

#endif
