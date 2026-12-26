/*
 *  AssetConverterLib: the post-processor that reduces the meshes of an asset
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

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFIER_H
#include "AssetConverterLib_CMeshSimplifier.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFIER_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFIER_H ? */

#include "AssetConverterLib_CSimplifyMeshesPostProcessor.h"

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

const CORE::CString CSimplifyMeshesPostProcessor::TypeName = "SimplifyMeshes";
const CORE::CString CSimplifyMeshesPostProcessor::ExtrasName = "reducedMeshes";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSimplifyMeshesPostProcessor::CSimplifyMeshesPostProcessor( void )
    : CIAssetPostProcessor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSimplifyMeshesPostProcessor::~CSimplifyMeshesPostProcessor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CSimplifyMeshesPostProcessor::GetName( void ) const
{GUCEF_TRACE;

    return TypeName;
}

/*-------------------------------------------------------------------------*/

UInt32
CSimplifyMeshesPostProcessor::GetVersion( void ) const
{GUCEF_TRACE;

    return 1;
}

/*-------------------------------------------------------------------------*/

bool
CSimplifyMeshesPostProcessor::IsActiveFor( const CAssetScene& scene, const CORE::CDataNode& settings ) const
{GUCEF_TRACE;

    CMeshSimplifySettings simplify;
    CORE::CString problem;
    // settings that are not allowed are for Process() to report
    return ( !simplify.Deserialize( settings, problem ) || simplify.HasTarget() ) && !scene.meshes.empty();
}

/*-------------------------------------------------------------------------*/

bool
CSimplifyMeshesPostProcessor::Process( CAssetScene& scene, const CORE::CDataNode& settings, CConversionReport& report )
{GUCEF_TRACE;

    CMeshSimplifySettings simplify;
    CORE::CString problem;
    if ( !simplify.Deserialize( settings, problem ) )
    {
        report.AddError( TypeName, "settings", problem );
        return false;
    }
    SimplifyScene( scene, simplify, report );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CSimplifyMeshesPostProcessor::SimplifyScene( CAssetScene& scene, const CMeshSimplifySettings& settings, CConversionReport& report )
{GUCEF_TRACE;

    if ( !settings.HasTarget() )
        return 0;
    UInt32 assetTriangles = 0, reducedMeshes = 0;
    for ( size_t m=0; m<scene.meshes.size(); ++m )
        assetTriangles += scene.meshes[ m ].GetTriangleCount();
    for ( size_t m=0; m<scene.meshes.size(); ++m )
    {
        const UInt32 triangles = scene.meshes[ m ].GetTriangleCount();
        if ( triangles < 2 || triangles < settings.minTriangles )
            continue;
        if ( !CIndexOrderOptimiser::CanRenumber( scene, (UInt32) m ) )
        {
            report.AddSkipped( TypeName, scene.meshes[ m ].name, "a cloth addresses the vertices by their number: the mesh is not reduced" );
            continue;
        }
        CAssetMesh reduced;
        CMeshSimplifyLevel level;
        if ( !CMeshSimplifier::Simplify( scene, scene.meshes[ m ], settings, settings.GetTargetTriangles( triangles, assetTriangles ), reduced, level ) )
        {
            report.AddInfo( TypeName, scene.meshes[ m ].name, "the mesh has no triangles to spare for these settings: it stays as it is" );
            continue;
        }
        scene.meshes[ m ] = reduced;
        ++reducedMeshes;
        const CORE::CString text = level.ToString();
        report.AddInfo( TypeName, scene.meshes[ m ].name, text );

        // the sidecar tells it too: a conversion that is taken from the cache has no report of its steps
        CORE::CDataNode* list = scene.extras.FindChild( ExtrasName );
        if ( GUCEF_NULL == list )
            list = scene.extras.AddChild( ExtrasName, GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* made = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        made->SetAttribute( "mesh", scene.meshes[ m ].name );
        made->SetAttribute( "sourceTriangles", triangles );
        made->SetAttribute( "triangles", scene.meshes[ m ].GetTriangleCount() );
        made->SetAttribute( "result", text );
    }
    return reducedMeshes;
}

/*-------------------------------------------------------------------------*/

bool
CSimplifyMeshesPostProcessor::ReadOption( const CORE::CString& option, const CORE::CString& value, CORE::CDataNode& settings, CORE::CString& problem )
{GUCEF_TRACE;

    if ( "simplify" == option )
    {
        const bool isPercentage = value.EndsWith( "%" );
        const Float32 number = CORE::StringToFloat( isPercentage ? value.SubstrFromRange( 0, value.Length() - 1 ) : value, -1.0f );
        if ( isPercentage || number < 2.0f )
        {
            const Float32 ratio = isPercentage ? number / 100.0f : number;
            if ( !( ratio > 0.0f && ratio < 1.0f ) )
            {
                problem = "give a number of triangles from 2, a part between 0 and 1 or a percentage";
                return false;
            }
            settings.SetAttribute( "ratio", ratio );
        }
        else
            settings.SetAttribute( "triangles", CORE::StringToUInt32( value, 0 ) );
    }
    else
    if ( "simplify-error" == option )
    {
        const Float32 deviation = CORE::StringToFloat( value, -1.0f );
        if ( !( deviation > 0.0f && deviation <= 1.0f ) )
        {
            problem = "give a part of the size of the mesh, above 0 and up to 1";
            return false;
        }
        settings.SetAttribute( "maxDeviation", deviation );
    }
    else
    {
        const Int32 equals = value.HasChar( '=', true );
        CORE::CDataNode known;
        CMeshSimplifySettings defaults;
        defaults.Serialize( known );
        const CORE::CString name = equals > 0 ? value.SubstrFromRange( 0, (UInt32) equals ) : CORE::CString::Empty;
        if ( name.IsNULLOrEmpty() || ( !known.GetAttributeValue( name ).IsInitialized() && "triangles" != name && "ratio" != name && "maxDeviation" != name ) )
        {
            problem = "give <name>=<value> with a setting of the reduction";
            return false;
        }
        settings.SetAttribute( name, value.SubstrFromRange( (UInt32) equals + 1, value.Length() ) );
    }
    CMeshSimplifySettings check;
    return check.Deserialize( settings, problem );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
