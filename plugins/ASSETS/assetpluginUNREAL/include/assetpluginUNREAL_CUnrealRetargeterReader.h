/*
 *  assetpluginUNREAL: Reads an IKRetargeter export into a retargeter document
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRETARGETERREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRETARGETERREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETRIGDOCUMENT_H
#include "AssetConverterLib_CAssetRigDocument.h"
#define ASSETCONVERTERLIB_CASSETRIGDOCUMENT_H
#endif /* ASSETCONVERTERLIB_CASSETRIGDOCUMENT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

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
 *  Reads an IKRetargeter export (the four serialisation forms of 5.0, 5.1 to 5.3, 5.4 to 5.5 and 5.6) into the "retargeter"
 *  document: the IK rigs it names (as references), the retarget poses, the chain map and the operation list, normalised to the
 *  operation order of 5.6.
 *
 *  STUB: filled in by the sub work package WS17f. Until then Read() fails with an error that says "not implemented yet".
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealRetargeterReader
{
    public:

    CUnrealRetargeterReader( void );

    bool Read( CUnrealPackage& package, UInt32 exportIndex, ASSETCONVERTER::CAssetRigDocument& out );

    const CORE::CString& GetError( void ) const;

    const CORE::CString::StringVector& GetNotes( void ) const;

    private:

    CUnrealRetargeterReader( const CUnrealRetargeterReader& src );            /**< not implemented */
    CUnrealRetargeterReader& operator=( const CUnrealRetargeterReader& src ); /**< not implemented */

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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRETARGETERREADER_H ? */
