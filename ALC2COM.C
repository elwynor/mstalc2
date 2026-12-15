/*****************************************************************************
 *                                                                           *
 *   ALC2COM.C (ALCCOM.C)                                           V3.12    *
 *                                                                           *
 *   ALCHEMY II: Computer handling routines.                                 *
 *                                                                           *
 *                                            - S. Brinker 2/28/89           *
 *   Worldgroup 3.2 Port, including bug fixes - R. Hadsall 1/17/2006 and     *
 *                                                         4/2/2021 (v3.1)   *
 *                                                                           *
 *   Major BBS V10 Port                       - R. Hadsall 8/3/2024          *
 *                                                                           *
 * Copyright (C) 2005-2024 Rick Hadsall.  All Rights Reserved.               *
 *                                                                           *
 * This program is free software: you can redistribute it and/or modify      * 
 * it under the terms of the GNU Affero General Public License as published  *
 * by the Free Software Foundation, either version 3 of the License, or      *
 * (at your option) any later version.                                       *
 *                                                                           *
 * This program is distributed in the hope that it will be useful,           *
 * but WITHOUT ANY WARRANTY; without even the implied warranty of            *
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the              *
 * GNU Affero General Public License for more details.                       *
 *                                                                           *
 * You should have received a copy of the GNU Affero General Public License  *
 * along with this program. If not, see <https://www.gnu.org/licenses/>.     *
 *                                                                           *
 *****************************************************************************/

#include "alc2.h"

static VOID rdnmsg(VOID);
static VOID who(VOID);
static VOID what(VOID);
static VOID becaus(VOID);
static VOID irou(VOID);
static SHORT fndwrd(CHAR *word);

static
VOID
rdnmsg(VOID)
{
     prfmsg(RDNM00+genrdn(0,5));
}

static
VOID
who(VOID)
{
     if (fndwrd("are") && fndwrd("you?")) {
          prfmsg(WHOMS0);
     }
     else if (fndwrd("is") && fndwrd("this?")) {
          prfmsg(WHOMS0);
     }
     else {
          rdnmsg();
     }
}

static
VOID
what(VOID)
{
     if (fndwrd("are") && fndwrd("you?")) {
          prfmsg(WHOMS0);
     }
     else if (fndwrd("truths?") && fndwrd("life?")) {
          if (alcptr->comstt == 1000) {
               prfmsg(YOUWIN,usaptr->userid);
               alcptr->flags|=WONGAM;
          }
          else {
               prfmsg(TRUQUE);
          }
     }
     else {
          prfmsg(NOQUES);
     }
}

static
VOID
becaus(VOID)
{
     if (margc == 1) {
          prfmsg(BECMSD,alcptr->altnam);
     }
     else {
          rstrin();
          prfmsg(BECMSA,margv[1]);
     }
}

static VOID
irou(VOID)
{
     prfmsg(IMSGEN);
}

static SHORT
fndwrd(CHAR *word)
{
     SHORT i;

     for (i=1 ; i < margc ; i++) {
          if (sameto(margv[i],word)) {
               return(1);
          }
     }
     return(0);
}

struct comcmd c8088a[6]={
     {"because",becaus},
     {"i",      irou},
     {"what",   what},
     {"what?",  rdnmsg},
     {"who",    who},
     {"who?",   rdnmsg}
};


VOID
mr8088(VOID)
{
     struct comcmd *ptr;

     setmbk(acmb);
     if (margc != 1) {
          bagwrd("8088");
          bagwrd("8088,");
     }
     if ((ptr=a2ccmp(margv[0],c8088a,6)) != NULL) {
          //(*(ptr->routine))();
         ptr->routine();
     }
     else {
          rdnmsg();
     }
     outprf(usrnum);
     alcptr->comstt=0;
}

