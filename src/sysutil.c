/*
 * sysutil.c - Minimal system utilities for DNR support
 *
 * Extracted from wallops-146 util.c by jcs@jcs.org
 * The notices from the top of that file follow.
 */

/*
 * Copyright (c) 2020-2022 joshua stein <jcs@jcs.org>
 * Copyright (c) 1998, 2015 Todd C. Miller <millert@openbsd.org>
 * Copyright (c) 1990, 1993
 *	The Regents of the University of California.  All rights reserved.
 *
 * Permission to use, copy, modify, and distribute this software for any
 * purpose with or without fee is hereby granted, provided that the above
 * copyright notice and this permission notice appear in all copies.
 *
 * THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
 * WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
 * ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
 * WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
 * ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
 * OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
 */

/* strcasecmp and strncasecmp:
 *
 * Copyright (c) 1987, 1993
 *	The Regents of the University of California.  All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. Neither the name of the University nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */

#include <Traps.h>
#include <OSUtils.h>
#include <Memory.h>
#include <Gestalt.h>
#include <string.h>

/* Retro68 Multiverse.h uses kOSTrapType/kToolboxTrapType instead of OSTrap/ToolTrap */
#ifndef OSTrap
#define OSTrap kOSTrapType
#define ToolTrap kToolboxTrapType
#endif

/* _GestaltDispatch trap number (0xA0AD) */
#ifndef _GestaltDispatch
#define _GestaltDispatch _Gestalt
#endif

#include <stdbool.h>

#include "sysutil.h"

TrapType
GetTrapType(unsigned long theTrap)
{
	if (BitAnd(theTrap, 0x0800) > 0)
		return ToolTrap;

	return OSTrap;
}

bool
TrapAvailable(unsigned long trap)
{
	TrapType trapType = ToolTrap;
	unsigned long numToolBoxTraps;

	if (NGetTrapAddress(_InitGraf, ToolTrap) ==
	    NGetTrapAddress(0xAA6E, ToolTrap))
		numToolBoxTraps = 0x200;
	else
		numToolBoxTraps = 0x400;

	trapType = GetTrapType(trap);
	if (trapType == ToolTrap) {
		trap = BitAnd(trap, 0x07FF);
		if (trap >= numToolBoxTraps)
			trap = _Unimplemented;
	}

	return (NGetTrapAddress(trap, trapType) !=
	    NGetTrapAddress(_Unimplemented, ToolTrap));
}


/* Machine type constants not in Retro68 Multiverse.h */
#ifndef gestaltMacSE030
#define gestaltMacSE030		9
#endif
#ifndef gestaltQuadra900
#define gestaltQuadra900	20
#endif
#ifndef gestaltPowerBook170
#define gestaltPowerBook170	21
#endif
#ifndef gestaltQuadra700
#define gestaltQuadra700	22
#endif
#ifndef gestaltPowerBook100
#define gestaltPowerBook100	24
#endif
#ifndef gestaltQuadra950
#define gestaltQuadra950	26
#endif

void
get_machine_name(char *buf, short buflen)
{
	long resp;
	const char *name;

	if (!TrapAvailable(_GestaltDispatch) ||
	    Gestalt(gestaltMachineType, &resp) != noErr) {
		strncpy(buf, "Macintosh", buflen - 1);
		buf[buflen - 1] = '\0';
		return;
	}

	switch (resp) {
	case gestaltClassic:
		name = "Macintosh 128K";
		break;
	case gestaltMacPlus:
		name = "Macintosh Plus";
		break;
	case gestaltMacSE:
		name = "Macintosh SE";
		break;
	case gestaltMacII:
		name = "Macintosh II";
		break;
	case gestaltMacIIx:
		name = "Macintosh IIx";
		break;
	case gestaltMacIIcx:
		name = "Macintosh IIcx";
		break;
	case gestaltMacSE030:
		name = "Macintosh SE/30";
		break;
	case gestaltMacIIci:
		name = "Macintosh IIci";
		break;
	case gestaltMacIIfx:
		name = "Macintosh IIfx";
		break;
	case gestaltMacClassic:
		name = "Macintosh Classic";
		break;
	case gestaltMacIIsi:
		name = "Macintosh IIsi";
		break;
	case gestaltMacLC:
		name = "Macintosh LC";
		break;
	case gestaltQuadra900:
		name = "Quadra 900";
		break;
	case gestaltPowerBook170:
		name = "PowerBook 170";
		break;
	case gestaltQuadra700:
		name = "Quadra 700";
		break;
	case gestaltPowerBook100:
		name = "PowerBook 100";
		break;
	case gestaltQuadra950:
		name = "Quadra 950";
		break;
	default:
		name = "Macintosh";
		break;
	}

	strncpy(buf, name, buflen - 1);
	buf[buflen - 1] = '\0';
}
