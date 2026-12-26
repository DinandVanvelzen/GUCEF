/*
 *  AssetConverterLib: the built-in post-processor that makes tangents for normal mapped submeshes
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

#include <math.h>
#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#include "AssetConverterLib_CIndexOrderOptimiser.h"
#define ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#endif /* ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H ? */

#ifndef ASSETCONVERTERLIB_CMESHPREPARATION_H
#include "AssetConverterLib_CMeshPreparation.h"
#define ASSETCONVERTERLIB_CMESHPREPARATION_H
#endif /* ASSETCONVERTERLIB_CMESHPREPARATION_H ? */

#include "AssetConverterLib_CGenerateTangentsPostProcessor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CGenerateTangentsPostProcessor::TypeName = "GenerateTangents";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGenerateTangentsPostProcessor::CGenerateTangentsPostProcessor( void )
    : CIAssetPostProcessor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGenerateTangentsPostProcessor::~CGenerateTangentsPostProcessor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CGenerateTangentsPostProcessor::GetName( void ) const
{GUCEF_TRACE;

    return TypeName;
}

/*-------------------------------------------------------------------------*/

UInt32
CGenerateTangentsPostProcessor::GetVersion( void ) const
{GUCEF_TRACE;

    return 3;
}

/*-------------------------------------------------------------------------*/

bool
CGenerateTangentsPostProcessor::Process( CAssetScene& scene, const CORE::CDataNode& /* settings */, CConversionReport& report )
{GUCEF_TRACE;

    UInt32 generated = 0, addedVertices = 0;
    for ( size_t m=0; m<scene.m_meshes.size(); ++m )
    {
        for ( size_t s=0; s<scene.m_meshes[ m ].subMeshes.size(); ++s )
        {
            CAssetSubMesh& subMesh = scene.m_meshes[ m ].subMeshes[ s ];
            if ( subMesh.HasTangents() || subMesh.m_materialIndex < 0 || (size_t) subMesh.m_materialIndex >= scene.m_materials.size() )
                continue;
            const CAssetTextureReference& normalMap = scene.m_materials[ subMesh.m_materialIndex ].m_normalTexture;
            if ( !normalMap.IsUsed() )
                continue;
            UInt32 added = 0;
            if ( CMeshPreparation::GenerateTangents( subMesh, normalMap.texCoord, CIndexOrderOptimiser::CanRenumber( scene, (UInt32) m ), &added ) )
            {
                ++generated;
                addedVertices += added;
            }
            else
                report.AddWarning( TypeName, scene.m_meshes[ m ].name + "/" + CORE::UInt32ToString( (UInt32) s ), "has a normal map but no normals or no UV set " + CORE::UInt32ToString( normalMap.texCoord ) + ": no tangents" );
        }
    }
    if ( generated > 0 )
        report.AddInfo( TypeName, "tangents", "the tangents of " + CORE::UInt32ToString( generated ) + " submesh(es) are generated from the UVs by the rules of MikkTSpace; " + CORE::UInt32ToString( addedVertices ) + " vertices are added where their tangents differ" );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
