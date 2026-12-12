/*
 *  assetpluginUNREAL: Reads an AnimSequence export of an editor package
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCEREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCE_H
#include "assetpluginUNREAL_CUnrealAnimSequence.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCE_H ? */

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
 *  Reads an export of the class AnimSequence in the three storage forms of the engine: the raw tracks of UE 4 (properties and native
 *  data), the AnimDataModel of UE 5.0 and 5.1, and the AnimationSequencerDataModel of UE 5.2 and later (through
 *  CUnrealAnimSequencerModelReader).
 *
 *  STUB: filled in by the sub work package WS3d. Until then Read() fails with the error "not implemented".
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealAnimSequenceReader
{
    public:

    CUnrealAnimSequenceReader( void );

    bool Read( CUnrealPackage& package, UInt32 exportIndex, CUnrealAnimSequence& out );

    const CORE::CString& GetError( void ) const;

    const CORE::CString::StringVector& GetNotes( void ) const;

    private:

    CUnrealAnimSequenceReader( const CUnrealAnimSequenceReader& src );            /**< not implemented */
    CUnrealAnimSequenceReader& operator=( const CUnrealAnimSequenceReader& src ); /**< not implemented */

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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCEREADER_H ? */
