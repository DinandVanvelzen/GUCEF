/*
 *  AssetWorkbenchLib: the reading and painting of the models of the surface inspection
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

#ifndef ASSETWORKBENCHLIB_CSURFACEINSPECTIONJOB_H
#include "AssetWorkbenchLib_CSurfaceInspectionJob.h"
#define ASSETWORKBENCHLIB_CSURFACEINSPECTIONJOB_H
#endif /* ASSETWORKBENCHLIB_CSURFACEINSPECTIONJOB_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#include "AssetConverterLib_CAssetPluginRegistry.h"
#define ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CIASSETEXPORTER_H
#include "AssetConverterLib_CIAssetExporter.h"
#define ASSETCONVERTERLIB_CIASSETEXPORTER_H
#endif /* ASSETCONVERTERLIB_CIASSETEXPORTER_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETLOADCONTROL_H
#include "AssetWorkbenchLib_CAssetLoadControl.h"
#define ASSETWORKBENCHLIB_CASSETLOADCONTROL_H
#endif /* ASSETWORKBENCHLIB_CASSETLOADCONTROL_H ? */

#ifndef ASSETWORKBENCHLIB_CSOURCEMODELREADER_H
#include "AssetWorkbenchLib_CSourceModelReader.h"
#define ASSETWORKBENCHLIB_CSOURCEMODELREADER_H
#endif /* ASSETWORKBENCHLIB_CSOURCEMODELREADER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** One mesh at rest without its skeleton, which is all that a painted model needs */
void
RemoveSkeleton( ASSETCONVERTER::CAssetScene& scene )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetScene made;
    made.m_name = scene.m_name;
    made.m_coordinateSystem = scene.m_coordinateSystem;
    made.m_materials = scene.m_materials;
    made.m_meshes = scene.m_meshes;
    for ( size_t m=0; m<made.m_meshes.size(); ++m )
        for ( size_t s=0; s<made.m_meshes[ m ].subMeshes.size(); ++s )
        {
            ASSETCONVERTER::CAssetSubMesh& subMesh = made.m_meshes[ m ].subMeshes[ s ];
            subMesh.m_joints.clear();
            subMesh.m_weights.clear();
            subMesh.m_influencesPerVertex = 0;
        }
    if ( !made.m_meshes.empty() )
        made.m_nodes[ made.AddNode( "Model" ) ].mesh = 0;
    scene = made;
}

/*-------------------------------------------------------------------------*/

void
GetBoundsOf( const ASSETCONVERTER::CAssetScene& scene, GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds )
{GUCEF_TRACE;

    typedef GEOMETRY::CTAxisAlignedBox3D< Float32 > TBox;

    bounds = TBox::Empty();
    for ( size_t s=0; !scene.m_meshes.empty() && s<scene.m_meshes[ 0 ].subMeshes.size(); ++s )
    {
        const ASSETCONVERTER::CAssetSubMesh::TFloatVector& positions = scene.m_meshes[ 0 ].subMeshes[ s ].m_positions;
        for ( size_t p=0; p+2<positions.size(); p+=3 )
        {
            const TBox::TPoint point( positions[ p ], positions[ p + 1 ], positions[ p + 2 ] );
            bounds.min = bounds.min.Min( point );
            bounds.max = bounds.max.Max( point );
        }
    }
}

} // namespace

/*-------------------------------------------------------------------------*/

CSurfaceInspectionJob::CPlace::CPlace( void )
    : m_vfsPath()
    , m_folder()
    , m_assetPath()
    , m_file()
    , m_problem()
    , m_model()
    , m_scene()
    , m_bounds()
    , m_facts()
    , m_isShown( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSurfaceInspectionJob::CSurfaceInspectionJob( void )
    : CIAssetLoadJob()
    , m_view( CSurfacePainter::VIEW_SHADED )
    , m_input()
    , m_exportFolder()
    , m_exportName()
    , m_problem()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSurfaceInspectionJob::~CSurfaceInspectionJob()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionJob::SetPlace( ESide side, const CORE::CString& vfsPath, const CORE::CString& intermediateVfsFolder, const CORE::CString& assetPath )
{GUCEF_TRACE;

    m_places[ side ].m_vfsPath = vfsPath;
    m_places[ side ].m_folder = intermediateVfsFolder;
    m_places[ side ].m_assetPath = assetPath;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionJob::SetModel( ESide side, const TInspectedModelPtr& model )
{GUCEF_TRACE;

    m_places[ side ].m_model = model;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionJob::SetView( CSurfacePainter::EView view, const CSurfacePainter::CInput& input )
{GUCEF_TRACE;

    m_view = view;
    m_input = input;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionJob::SetExport( const CORE::CString& vfsFolder, const CORE::CString& name )
{GUCEF_TRACE;

    m_exportFolder = vfsFolder;
    m_exportName = name;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionJob::MakeShown( CPlace& place, const char* sideName )
{GUCEF_TRACE;

    if ( CSurfacePainter::VIEW_SHADED == m_view )
    {
        place.m_scene = place.m_model->GetScene();
        place.m_file = place.m_vfsPath;
        CSurfacePainter::MeasureDensity( place.m_scene, place.m_model->GetTextures(), place.m_facts );
        place.m_facts.triangles = place.m_scene.GetTriangleCount();
    }
    else
    {
        m_input.textures = place.m_model->GetTextures();
        if ( !CSurfacePainter::Paint( place.m_model->GetScene(), m_view, m_input, place.m_scene, place.m_facts, place.m_problem ) )
            return;
    }
    CSourceModelReader::MakeOneMesh( place.m_scene );
    if ( place.m_scene.m_meshes.empty() )
    {
        place.m_problem = "The model has no geometry";
        return;
    }
    GetBoundsOf( place.m_scene, place.m_bounds );
    if ( CSurfacePainter::VIEW_SHADED != m_view )
    {
        RemoveSkeleton( place.m_scene );
        if ( !m_exportFolder.IsNULLOrEmpty() )
        {
            place.m_scene.m_name = m_exportName + "_" + sideName;
            place.m_file = ASSETCONVERTER::CVfsPaths::Join( m_exportFolder, place.m_scene.m_name + ".gltf" );
            ASSETCONVERTER::TAssetExporterPtr exporter;
            ASSETCONVERTER::CAssetConverterGlobal* global = ASSETCONVERTER::CAssetConverterGlobal::Instance();
            ASSETCONVERTER::CConversionReport report;
            report.SelectAsset( place.m_scene.m_name );
            if ( GUCEF_NULL == global || !global->GetPluginRegistry().TryGetExporter( "gltf", exporter ) || !exporter->Export( place.m_scene, m_exportFolder, report ) )
            {
                place.m_problem = "The painted model cannot be written: " + ( GUCEF_NULL != global && !exporter.IsNULL() ? report.ToSummaryText() : CORE::CString( "the glTF exporter plugin is not loaded" ) );
                return;
            }
        }
    }
    place.m_isShown = true;
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceInspectionJob::Prepare( CAssetLoadControl& control )
{GUCEF_TRACE;

    bool hasModel = false;
    for ( UInt32 s=0; s<(UInt32) SIDE_COUNT && !control.IsCancelled(); ++s )
    {
        CPlace& place = m_places[ s ];
        if ( place.m_model.IsNULL() && !place.m_vfsPath.IsNULLOrEmpty() )
        {
            TInspectedModelPtr model( GUCEF_NEW CInspectedModel() );
            // the control is not given to the reader, whose progress starts at zero for each model
            if ( model->Read( place.m_vfsPath, place.m_folder, place.m_assetPath, GUCEF_NULL, place.m_problem ) )
                place.m_model = model;
        }
        hasModel = hasModel || !place.m_model.IsNULL();
    }
    if ( control.IsCancelled() )
    {
        m_problem = "Cancelled";
        return false;
    }
    if ( !hasModel )
    {
        m_problem = m_places[ SIDE_SOURCE ].m_problem.IsNULLOrEmpty() ? m_places[ SIDE_RESULT ].m_problem : m_places[ SIDE_SOURCE ].m_problem;
        return false;
    }
    if ( CSurfacePainter::VIEW_DENSITY == m_view && !( m_input.wantedDensity > 0.0f ) )
    {
        // both sides on one scale
        for ( Int32 s=(Int32) SIDE_COUNT - 1; s>=0 && !( m_input.wantedDensity > 0.0f ); --s )
        {
            CSurfacePainter::CFacts facts;
            if ( !m_places[ s ].m_model.IsNULL() )
                CSurfacePainter::MeasureDensity( m_places[ s ].m_model->GetScene(), m_places[ s ].m_model->GetTextures(), facts );
            m_input.wantedDensity = facts.medianDensity;
        }
    }
    for ( UInt32 s=0; s<(UInt32) SIDE_COUNT && !control.IsCancelled(); ++s )
        if ( !m_places[ s ].m_model.IsNULL() )
            MakeShown( m_places[ s ], SIDE_SOURCE == s ? "source" : "result" );
    return !control.IsCancelled();
}

/*-------------------------------------------------------------------------*/

CIAssetLoadJob::EStepResult
CSurfaceInspectionJob::Step( void )
{GUCEF_TRACE;

    return STEP_DONE;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionJob::Discard( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CSurfaceInspectionJob::GetProblem( void ) const
{GUCEF_TRACE;

    return m_problem;
}

/*-------------------------------------------------------------------------*/

CSurfacePainter::EView
CSurfaceInspectionJob::GetView( void ) const
{GUCEF_TRACE;

    return m_view;
}

/*-------------------------------------------------------------------------*/

const TInspectedModelPtr&
CSurfaceInspectionJob::GetModel( ESide side ) const
{GUCEF_TRACE;

    return m_places[ side ].m_model;
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceInspectionJob::HasShown( ESide side ) const
{GUCEF_TRACE;

    return m_places[ side ].m_isShown;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSurfaceInspectionJob::GetProblemOfSide( ESide side ) const
{GUCEF_TRACE;

    return m_places[ side ].m_problem;
}

/*-------------------------------------------------------------------------*/

const ASSETCONVERTER::CAssetScene&
CSurfaceInspectionJob::GetShownScene( ESide side ) const
{GUCEF_TRACE;

    return m_places[ side ].m_scene;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSurfaceInspectionJob::GetShownFile( ESide side ) const
{GUCEF_TRACE;

    return m_places[ side ].m_file;
}

/*-------------------------------------------------------------------------*/

const GEOMETRY::CTAxisAlignedBox3D< Float32 >&
CSurfaceInspectionJob::GetBounds( ESide side ) const
{GUCEF_TRACE;

    return m_places[ side ].m_bounds;
}

/*-------------------------------------------------------------------------*/

const CSurfacePainter::CFacts&
CSurfaceInspectionJob::GetFacts( ESide side ) const
{GUCEF_TRACE;

    return m_places[ side ].m_facts;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
