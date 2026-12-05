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

#ifndef GUCEF_GUPPACK_CGUPPACKDELTASETTINGS_H
#define GUCEF_GUPPACK_CGUPPACKDELTASETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_ETYPES_H
#include "gucefGUPPACK_ETypes.h"
#define GUCEF_GUPPACK_ETYPES_H
#endif /* GUCEF_GUPPACK_ETYPES_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The settings of a delta generation. The identity and the security of the delta are those of the builder settings,
 *  so a delta is signed, protected and sealed with the same means as a pack.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackDeltaSettings
{
    public:

    CGupPackDeltaSettings( void );
    CGupPackDeltaSettings( const CGupPackDeltaSettings& src );
    CGupPackDeltaSettings& operator=( const CGupPackDeltaSettings& src );
    ~CGupPackDeltaSettings();

    /** identity (pack id, title id), chunking, block size and security of the delta; the security settings sign the delta, protect its sections and seal the blocks of roots that are not packs */
    const CGupPackBuilderSettings& GetBuilder( void ) const;
    CGupPackBuilderSettings& GetBuilder( void );
    void SetBuilder( const CGupPackBuilderSettings& value );

    /** how the entries of a root that is not a pack are stored in blocks: compression scope and codec */
    const CGupPackEntrySettings& GetEntryDefaults( void ) const;
    CGupPackEntrySettings& GetEntryDefaults( void );
    void SetEntryDefaults( const CGupPackEntrySettings& value );

    /** the generation of the base when the base is not a pack, 0 = 1 */
    UInt64 GetBaseGeneration( void ) const;
    void SetBaseGeneration( UInt64 value );

    /** the generation of the result when the result is not a pack, 0 = the generation of the base + 1 */
    UInt64 GetResultGeneration( void ) const;
    void SetResultGeneration( UInt64 value );

    /** when the base is a pack: take the identity, the chunking, the block size and the compression of its entries, so that the blocks of unchanged content have the same ids */
    bool GetInheritFromBase( void ) const;
    void SetInheritFromBase( bool value );

    /** when the result is a signed pack: carry its signed index, so that the delta can be applied and verified without any other input */
    bool GetEmbedResultIndex( void ) const;
    void SetEmbedResultIndex( bool value );

    /** a file whose content is the same and whose modification time differs is an attribute change; off, the content decides */
    bool GetCompareModificationTimes( void ) const;
    void SetCompareModificationTimes( bool value );

    /** read, hash, compress and seal on the workers of the library */
    bool GetUseWorkers( void ) const;
    void SetUseWorkers( bool value );

    const CORE::CString& GetCreatorTool( void ) const;
    void SetCreatorTool( const CORE::CString& value );

    private:

    CGupPackBuilderSettings m_builder;
    CGupPackEntrySettings m_entryDefaults;
    UInt64 m_baseGeneration;
    UInt64 m_resultGeneration;
    bool m_inheritFromBase;
    bool m_embedResultIndex;
    bool m_compareModificationTimes;
    bool m_useWorkers;
    CORE::CString m_creatorTool;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKDELTASETTINGS_H ? */
