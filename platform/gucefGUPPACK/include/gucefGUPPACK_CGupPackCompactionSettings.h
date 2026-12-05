/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#ifndef GUCEF_GUPPACK_CGUPPACKCOMPACTIONSETTINGS_H
#define GUCEF_GUPPACK_CGUPPACKCOMPACTIONSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_ETYPES_H
#include "gucefGUPPACK_ETypes.h"
#define GUCEF_GUPPACK_ETYPES_H
#endif /* GUCEF_GUPPACK_ETYPES_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKUPDATESETTINGS_H
#include "gucefGUPPACK_CGupPackUpdateSettings.h"
#define GUCEF_GUPPACK_CGUPPACKUPDATESETTINGS_H
#endif /* GUCEF_GUPPACK_CGUPPACKUPDATESETTINGS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKBUILDERSETTINGS_H
#include "gucefGUPPACK_CGupPackBuilderSettings.h"
#define GUCEF_GUPPACK_CGUPPACKBUILDERSETTINGS_H
#endif /* GUCEF_GUPPACK_CGUPPACKBUILDERSETTINGS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKENTRYSETTINGS_H
#include "gucefGUPPACK_CGupPackEntrySettings.h"
#define GUCEF_GUPPACK_CGUPPACKENTRYSETTINGS_H
#endif /* GUCEF_GUPPACK_CGUPPACKENTRYSETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/** How a compaction makes the new pack */
enum EGupPackCompactionMode
{
    GUPPACK_COMPACT_AUTO = 0,       /**< reassembled when the top layer carries the signed index of its result, rebuilt otherwise */
    GUPPACK_COMPACT_REASSEMBLE,     /**< the pack that the top layer makes, with the signature of the publisher: the blocks are moved and nothing is signed here. Needs the signed index of the result */
    GUPPACK_COMPACT_REBUILD         /**< a new pack of the merged content through the builder, signed with the key of the settings (or not signed): its signed root is a new one */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The settings of a compaction. A rebuild keeps the chunking mode, the block size and the codec of the entries and the protection
 *  (encrypted blocks, protected sections) of the base pack unless they are overridden; what it needs besides is the signing key, in
 *  the security settings of the builder settings, when the new pack is to be signed.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackCompactionSettings
{
    public:

    CGupPackCompactionSettings( void );

    ~CGupPackCompactionSettings();

    /** the file access, the policy and the observer */
    const CGupPackUpdateSettings& GetUpdate( void ) const;
    void SetUpdate( const CGupPackUpdateSettings& value );

    /** how the new pack is made */
    EGupPackCompactionMode GetMode( void ) const;
    void SetMode( EGupPackCompactionMode value );

    /** for a rebuild: the signing key and channel, and whatever is overridden */
    const CGupPackBuilderSettings& GetBuilder( void ) const;
    void SetBuilder( const CGupPackBuilderSettings& value );

    /** for a rebuild: the compression of the entries, when it is overridden */
    const CGupPackEntrySettings& GetEntryDefaults( void ) const;
    void SetEntryDefaults( const CGupPackEntrySettings& value );

    /** a rebuild uses the chunking mode, the block size and the sizes of content defined chunking of the builder settings instead of those of the base pack */
    bool GetOverrideChunking( void ) const;
    void SetOverrideChunking( bool value );

    /** a rebuild uses the compression of the entry defaults for every entry instead of the compression that each entry had */
    bool GetOverrideCompression( void ) const;
    void SetOverrideCompression( bool value );

    /** a rebuild uses the encryption and the protection of the builder settings instead of those of the base pack */
    bool GetOverrideProtection( void ) const;
    void SetOverrideProtection( bool value );

    /** a rebuild uses the layout (single file or split, the size of a volume) of the builder settings instead of that of the base pack */
    bool GetOverrideLayout( void ) const;
    void SetOverrideLayout( bool value );

    private:

    CGupPackUpdateSettings m_update;
    EGupPackCompactionMode m_mode;
    CGupPackBuilderSettings m_builder;
    CGupPackEntrySettings m_entryDefaults;
    bool m_overrideChunking;
    bool m_overrideCompression;
    bool m_overrideProtection;
    bool m_overrideLayout;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKCOMPACTIONSETTINGS_H ? */
