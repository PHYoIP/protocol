/*
author          Oliver Blaser
date            07.02.2026
copyright       MIT - Copyright (c) 2026 Oliver Blaser
*/

#ifndef IG_PHYOIP_PROTOCOL_DISCOP_H
#define IG_PHYOIP_PROTOCOL_DISCOP_H

#include <stdint.h>

#include "bits/macros.h"
#include "bits/ports-discop.h"


#ifdef __cplusplus
extern "C" {
#endif

___PHYOIP_PACK_PUSH();

/*! \addtogroup grp_protocol_discop
 * @{
 */



/**
 * @brief Server discovery protocol header.
 */
struct phyoip_discophdr
{
    uint8_t hsize;  ///< header size in bytes
    uint16_t dsize; ///< data size in bytes
    uint8_t type;
} ___PHYOIP_ATTR_PACKED;

//! \name Type
/// @{
#define PHYOIP_DISCOP_SEEK (1)
#define PHYOIP_DISCOP_INFO (2) ///< server info
/// @}



/**
 * @brief Server info data.
 *
 * Also contains `phyoip_cmppi` at `hsize + pioffs`.
 */
struct phyoip_discopinfo
{
    uint16_t port;      ///< port on which the server is listening for TCP connections
    uint16_t discoport; ///< port on which the server is listening for the \ref grp_protocol_discop
    uint16_t pioffs;    ///< peer info offset in bytes
    uint8_t bcastint;   ///< [s] interval of the periodic broadcast, zero if the server doesn't broadcast
} ___PHYOIP_ATTR_PACKED;



/*! @} */

___PHYOIP_PACK_POP();

#ifdef __cplusplus
}
#endif

#endif // IG_PHYOIP_PROTOCOL_DISCOP_H
