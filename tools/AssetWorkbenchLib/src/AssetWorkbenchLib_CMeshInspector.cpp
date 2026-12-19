/*
 *  AssetWorkbenchLib: the statistics of a mesh as the inspector shows them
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H
#include "gucefGUI_CPropertyRowDescriptor.h"
#define GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H
#endif /* GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H ? */

#include "AssetWorkbenchLib_CMeshInspector.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
Number( Float64 value, Int32 decimals )
{
    return GUI::CPropertyRowDescriptor::NumberToText( value, decimals );
}

CORE::CString
YesNo( bool value )
{
    return value ? "yes" : "no";
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CMeshInspector::FormatByteCount( UInt64 bytes )
{GUCEF_TRACE;

    if ( bytes < 1024 )
        return CORE::UInt64ToString( bytes ) + " B";
    if ( bytes < 1024 * 1024 )
        return Number( (Float64) bytes / 1024.0, 1 ) + " KB";
    if ( bytes < 1024ULL * 1024ULL * 1024ULL )
        return Number( (Float64) bytes / ( 1024.0 * 1024.0 ), 2 ) + " MB";
    return Number( (Float64) bytes / ( 1024.0 * 1024.0 * 1024.0 ), 2 ) + " GB";
}

/*-------------------------------------------------------------------------*/

void
CMeshInspector::WriteToDataNode( const SMeshStatistics& statistics, CORE::CDataNode& node )
{GUCEF_TRACE;

    CORE::CDataNode* counts = node.AddChild( "Statistics" );
    counts->SetAttribute( "Vertices", CORE::UInt32ToString( statistics.vertexCount ) );
    counts->SetAttribute( "Triangles", CORE::UInt32ToString( statistics.triangleCount ) );
    counts->SetAttribute( "Submeshes", CORE::UInt32ToString( statistics.subMeshCount ) );
    counts->SetAttribute( "Bones", CORE::UInt32ToString( statistics.boneCount ) );
    counts->SetAttribute( "Animations", CORE::UInt32ToString( statistics.animationCount ) );
    counts->SetAttribute( "LodLevels", CORE::UInt32ToString( statistics.lodLevelCount ) );
    counts->SetAttribute( "Materials", CORE::UInt32ToString( statistics.materialCount ) );
    counts->SetAttribute( "Textures", CORE::UInt32ToString( statistics.textureCount ) );
    counts->SetAttribute( "TextureMemory", FormatByteCount( statistics.textureMemory ) );

    CORE::CDataNode* features = node.AddChild( "Features" );
    features->SetAttribute( "Normals", YesNo( statistics.hasNormals ) );
    features->SetAttribute( "Tangents", YesNo( statistics.hasTangents ) );
    features->SetAttribute( "VertexColours", YesNo( statistics.hasVertexColours ) );
    features->SetAttribute( "Skeleton", YesNo( statistics.hasSkeleton ) );
    features->SetAttribute( "UvSets", CORE::UInt32ToString( statistics.uvSetCount ) );

    CORE::CDataNode* bounds = node.AddChild( "Bounds" );
    bounds->SetAttribute( "Minimum", Number( statistics.boundsMin[ 0 ], 3 ) + ", " + Number( statistics.boundsMin[ 1 ], 3 ) + ", " + Number( statistics.boundsMin[ 2 ], 3 ) );
    bounds->SetAttribute( "Maximum", Number( statistics.boundsMax[ 0 ], 3 ) + ", " + Number( statistics.boundsMax[ 1 ], 3 ) + ", " + Number( statistics.boundsMax[ 2 ], 3 ) );
    bounds->SetAttribute( "Size", Number( statistics.boundsMax[ 0 ] - statistics.boundsMin[ 0 ], 3 ) + " x " + Number( statistics.boundsMax[ 1 ] - statistics.boundsMin[ 1 ], 3 )
        + " x " + Number( statistics.boundsMax[ 2 ] - statistics.boundsMin[ 2 ], 3 ) );
    bounds->SetAttribute( "Radius", Number( statistics.boundingRadius, 3 ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
