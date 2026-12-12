/*
 *  assetpluginUNREAL: Reads a ParticleSystem (Cascade) export of an editor package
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADEREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADE_H
#include "assetpluginUNREAL_CUnrealCascade.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads a ParticleSystem export: its emitters, their levels of detail and the modules of the first level into a CUnrealCascade.
 *
 *  STUB: filled in by the sub work package WS3h. Until then Read() fails with the error "not implemented".
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealCascadeReader
{
    public:

    CUnrealCascadeReader( void );

    bool Read( CUnrealPackage& package, UInt32 systemExport, CUnrealCascade& out );

    const CORE::CString& GetError( void ) const;

    const CORE::CString::StringVector& GetNotes( void ) const;

    private:

    /** Reads the level 0 of the emitter at the export; false (with a note) when the emitter cannot be read */
    bool ReadEmitter( CUnrealPackage& package, CUnrealExportPropertyCache& cache, Int32 emitterExport, UInt32 position, CUnrealCascade::SEmitter& emitter );

    CUnrealCascadeReader( const CUnrealCascadeReader& src );            /**< not implemented */
    CUnrealCascadeReader& operator=( const CUnrealCascadeReader& src ); /**< not implemented */

    CORE::CString m_error;
    CORE::CString::StringVector m_notes;
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADEREADER_H ? */
