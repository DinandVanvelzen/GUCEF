/*
 *  assetcookerOGRECOMMON: what the cookers of the Ogre lines share: names, script writers and tables without Ogre itself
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CHIDDENFACENAMES_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CHIDDENFACENAMES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The names a cooked mesh gives to the triangles that hidden face sets hide (CAssetSubMesh::hiddenBy): a submesh of their own
 *  with a variant of its material. The names of the sets are in both, so a runtime that switches the sets finds them.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CHiddenFaceNames
{
    public:

    /** The material of the hidden triangles: '<material>/hiddenBy=<set>+<set>'; the part before "/hiddenBy=" is the base material */
    static CORE::CString MaterialNameOf( const CORE::CString& baseMaterialName, const ASSETCONVERTER::CAssetScene& scene, UInt32 hiddenBy );

    /**
     *  The hidden face sets that are worn: those of the sets that are active, after the setting "hiddenFaceSets" of the pack
     *  (a list of names, or "none") has chosen others when it is there. Unknown names are reported
     */
    static UInt32 GetWornSets( ASSETCONVERTER::CAssetHiddenFaceSet::THiddenFaceSetVector& hiddenFaceSets ,
                               const CORE::CDataNode& settings                                            ,
                               const CORE::CString& reportSource                                          ,
                               const CORE::CString& assetStem                                             ,
                               ASSETCONVERTER::CConversionReport& report                                  );

    /** The submesh of the hidden triangles: 'hiddenBy=<set>+<set>#<index>', with the index of the submesh in its mesh for a unique name */
    static CORE::CString SubMeshNameOf( const ASSETCONVERTER::CAssetScene& scene, UInt32 hiddenBy, UInt32 index );

    private:

    CHiddenFaceNames( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CHIDDENFACENAMES_H ? */
