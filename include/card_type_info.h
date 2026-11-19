/* card_type_info.h: CMemCard's type-information record, for the files that don't own it. The file that builds it
 * (card_create_and_write_file.c) reaches it gp-relative, so it owns it with OWN and cannot include this header. */
#ifndef CARD_TYPE_INFO_H
#define CARD_TYPE_INFO_H
#include "cxx_rtti.h"

extern CxxTypeInfo cmemcard_type_info_record AT(0x411468);   /* CMemCard's record (verified: CRLHMemCard's names it as its base) */

#endif
