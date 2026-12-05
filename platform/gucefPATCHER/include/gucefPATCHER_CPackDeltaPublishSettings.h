/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_PATCHER_CPACKDELTAPUBLISHSETTINGS_H
#define GUCEF_PATCHER_CPACKDELTAPUBLISHSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PATCHER_MACROS_H
#include "gucefPATCHER_macros.h"
#define GUCEF_PATCHER_MACROS_H
#endif /* GUCEF_PATCHER_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE { class CDataNode; }
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the publisher does for packs (notes of the delta packs, section 12.7): for each file of the source with one of
 *  the extensions, a delta from the pack of the previous release of the channel to the new pack, and the links of the
 *  previous release that lead to that pack, up to the window. The strategy of the kind (a CContentUpdateRegistry that
 *  the publisher is given) makes the deltas.
 *
 *  A link whose delta is larger than maxLinkPercentOfPack percent of the new pack is not published, and then none of the
 *  older ones either (a chain with a gap leads nowhere): the release starts a new chain, whose base is its own pack.
 *  The scratch path is a VFS directory on a writeable mount, outside the source and the repository, where the previous
 *  pack and the work files of the publish are made; it is emptied of what the publish made when the publish ends.
 *  The configuration names are those of the members. Plain data, no locks.
 */
class GUCEF_PATCHER_EXPORT_CPP CPackDeltaPublishSettings : public CORE::CIConfigurable
{
    public:

    static const UInt32 DefaultWindow = 4;
    static const UInt32 DefaultMaxLinkPercentOfPack = 50;
    static const UInt32 MaxWindow = 64;

    bool enabled;                               /**< publish deltas of packs; default false */
    CORE::CString kind;                         /**< the kind of the strategy; default "guppack" */
    CORE::CString::StringSet extensions;        /**< lower case, without the dot: the files that are packs; default "guppack" */
    UInt32 window;                              /**< the links of a pack that a release carries, at least 1; default 4 */
    UInt32 maxLinkPercentOfPack;                /**< 1 to 100; default 50 */
    CORE::CString scratchPath;                  /**< VFS directory for the work of the publish; required when enabled */

    CPackDeltaPublishSettings( void );
    CPackDeltaPublishSettings( const CPackDeltaPublishSettings& src );
    virtual ~CPackDeltaPublishSettings();

    CPackDeltaPublishSettings& operator=( const CPackDeltaPublishSettings& src );

    /** Whether the file name (a path of the release) is a pack: its extension is one of the extensions */
    bool IsPackFile( const CORE::CString& path ) const;

    /** Whether the settings can be used; the first problem in words when not */
    bool IsValid( CORE::CString& problem ) const;

    virtual bool SaveConfig( CORE::CDataNode& config ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CPACKDELTAPUBLISHSETTINGS_H ? */
