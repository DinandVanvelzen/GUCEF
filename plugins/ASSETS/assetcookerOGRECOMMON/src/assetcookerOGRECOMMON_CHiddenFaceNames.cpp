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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETHIDDENFACESET_H
#include "AssetConverterLib_CAssetHiddenFaceSet.h"
#define ASSETCONVERTERLIB_CASSETHIDDENFACESET_H
#endif /* ASSETCONVERTERLIB_CASSETHIDDENFACESET_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#include "assetcookerOGRECOMMON_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H ? */

#include "assetcookerOGRECOMMON_CHiddenFaceNames.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CHiddenFaceNames::MaterialNameOf( const CORE::CString& baseMaterialName, const ASSETCONVERTER::CAssetScene& scene, UInt32 hiddenBy )
{GUCEF_TRACE;

    return baseMaterialName + "/hiddenBy=" + COutputNames::Sanitize( ASSETCONVERTER::CAssetHiddenFaceSet::NamesOf( scene.m_hiddenFaceSets, hiddenBy, "+" ), "set" );
}

/*-------------------------------------------------------------------------*/

UInt32
CHiddenFaceNames::GetWornSets( ASSETCONVERTER::CAssetHiddenFaceSet::THiddenFaceSetVector& hiddenFaceSets ,
                               const CORE::CDataNode& settings                                            ,
                               const CORE::CString& reportSource                                          ,
                               const CORE::CString& assetStem                                             ,
                               ASSETCONVERTER::CConversionReport& report                                  )
{GUCEF_TRACE;

    CORE::CString::StringVector chosenSets;
    if ( !hiddenFaceSets.empty() && settings.GetStringListByName( "hiddenFaceSets", chosenSets ) )
    {
        CORE::CString::StringVector unknown;
        ASSETCONVERTER::CAssetHiddenFaceSet::Activate( hiddenFaceSets, chosenSets, unknown );
        for ( size_t u=0; u<unknown.size(); ++u )
            report.AddWarning( reportSource, assetStem, "the setting hiddenFaceSets names " + unknown[ u ] + ", which is not a hidden face set of the asset" );
    }
    return ASSETCONVERTER::CAssetHiddenFaceSet::GetActiveMask( hiddenFaceSets );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CHiddenFaceNames::SubMeshNameOf( const ASSETCONVERTER::CAssetScene& scene, UInt32 hiddenBy, UInt32 index )
{GUCEF_TRACE;

    return "hiddenBy=" + COutputNames::Sanitize( ASSETCONVERTER::CAssetHiddenFaceSet::NamesOf( scene.m_hiddenFaceSets, hiddenBy, "+" ), "set" ) + "#" + CORE::UInt32ToString( index );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
