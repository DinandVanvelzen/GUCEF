/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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

#include "assetcookerOGRE_CMeshLodDocument.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

Float32
CMeshLodDocument::ToValueFraction( Float32 screenSize, Float32 hysteresis )
{GUCEF_TRACE;

    if ( screenSize <= 0.0f || hysteresis <= 0.0f )
        return 0.0f;
    // a hysteresis of the size of the level or more would hold the level for ever
    const Float32 held = hysteresis > screenSize * 0.9f ? screenSize * 0.9f : hysteresis;
    const Float32 ratio = screenSize / ( screenSize - held );
    return ratio * ratio - 1.0f;
}

/*-------------------------------------------------------------------------*/

bool
CMeshLodDocument::Build( UInt32 minLod, const CLodCooker::TLevelVector& appliedLevels, CORE::CDataNode& document )
{GUCEF_TRACE;

    document.Clear();
    bool anyHysteresis = false;
    for ( size_t l=0; l<appliedLevels.size(); ++l )
        anyHysteresis = anyHysteresis || appliedLevels[ l ].hysteresis > 0.0f;
    if ( 0 == minLod && !anyHysteresis )
        return false;

    document.SetNodeType( GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "format", "meshlod" );
    document.SetAttribute( "version", (UInt32) 1 );
    document.SetAttribute( "minLod", minLod );
    CORE::CDataNode* levels = document.AddChild( "levels", GUCEF_DATATYPE_ARRAY );
    for ( size_t l=0; l<appliedLevels.size(); ++l )
    {
        CORE::CDataNode* level = levels->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        level->SetAttribute( "lod", (UInt32) ( l + 1 ) );
        level->SetAttribute( "screenSize", appliedLevels[ l ].screenRelativeHeight );
        level->SetAttribute( "hysteresis", ToValueFraction( appliedLevels[ l ].screenRelativeHeight, appliedLevels[ l ].hysteresis ) );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
