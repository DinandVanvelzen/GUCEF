/*
 *  gucefSFX: GUCEF module providing engine independent definitions of special effects: visual and audio effect layers, libraries and the interfaces the players use
 *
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

#ifndef GUCEF_SFX_CSPECIALEFFECTLIBRARY_H
#define GUCEF_SFX_CSPECIALEFFECTLIBRARY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_SFX_MACROS_H
#include "gucefSFX_macros.h"
#define GUCEF_SFX_MACROS_H
#endif /* GUCEF_SFX_MACROS_H ? */

#ifndef GUCEF_AUDIO_CAUDIOFXPLAYER_H
#include "gucefAUDIO_CAudioFxPlayer.h"
#define GUCEF_AUDIO_CAUDIOFXPLAYER_H
#endif /* GUCEF_AUDIO_CAUDIOFXPLAYER_H ? */

#ifndef GUCEF_SFX_CSPECIALEFFECTDEFINITION_H
#include "gucefSFX_CSpecialEffectDefinition.h"
#define GUCEF_SFX_CSPECIALEFFECTDEFINITION_H
#endif /* GUCEF_SFX_CSPECIALEFFECTDEFINITION_H ? */

#ifndef GUCEF_SFX_CEFFECTLIBRARY_H
#include "gucefSFX_CEffectLibrary.h"
#define GUCEF_SFX_CEFFECTLIBRARY_H
#endif /* GUCEF_SFX_CEFFECTLIBRARY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Special effect definitions by id, and the loading of a folder of effects through the VFS: ".gupsfx" into this
 *  library, ".gupvfx" into a CEffectLibrary and ".gupafx" into a CAudioFxLibrary (with the clips resolved to VFS paths
 *  next to the file). A later definition with the same id replaces the earlier one.
 */
class GUCEF_SFX_PUBLIC_CPP CSpecialEffectLibrary
{
    public:

    typedef GUCEF::vector< CORE::CString > TStringVector;

    CSpecialEffectLibrary( void );
    virtual ~CSpecialEffectLibrary();

    bool Add( const CSpecialEffectDefinition& definition, bool* replaced = GUCEF_NULL );
    bool Remove( const CORE::CString& id );
    void Clear( void );

    TSpecialEffectDefinitionPtr Find( const CORE::CString& id ) const;
    bool Contains( const CORE::CString& id ) const;
    void GetIds( TStringVector& ids ) const;

    /** Reads a ".gupsfx" through the VFS */
    bool LoadFile( const CORE::CString& vfsPath, bool* replaced = GUCEF_NULL );

    /** Reads a ".gupafx" through the VFS into 'audio', its clips resolved against the folder of the file */
    static bool LoadAudioFile( const CORE::CString& vfsPath, AUDIO::CAudioFxLibrary& audio, bool* replaced = GUCEF_NULL );

    /**
     *  Reads every ".gupsfx", ".gupvfx" and ".gupafx" of a VFS folder into this library, 'visual' and 'audio' (either
     *  may be NULL to skip its kind). The count of definitions read; the paths that failed go into 'failed'
     */
    UInt32 LoadDirectory( const CORE::CString& vfsDir, bool recursive, CEffectLibrary* visual, AUDIO::CAudioFxLibrary* audio,
                          TStringVector* failed = GUCEF_NULL );

    static bool ReadDefinition( const CORE::CDataNode& document, CSpecialEffectDefinition& definition );
    static bool ReadDefinitionFromJson( const CORE::CString& json, CSpecialEffectDefinition& definition );
    static bool WriteDefinitionToJson( const CSpecialEffectDefinition& definition, CORE::CString& json );

    private:

    typedef GUCEF::map< CORE::CString, TSpecialEffectDefinitionPtr > TDefinitionMap;

    TDefinitionMap m_definitions;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SFX_CSPECIALEFFECTLIBRARY_H ? */
