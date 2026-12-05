/*
 *  AssetWorkbenchLib: the work of a rig edit session that runs on a thread of a pool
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

#include "gucefCORE_Logging.h"
#include "gucefVFS_CVfsGlobal.h"
#include "gucefVFS_CVFS.h"
#include "AssetConverterLib_CAssetConverterGlobal.h"
#include "AssetConverterLib_CAssetPluginRegistry.h"
#include "AssetConverterLib_CAssetPackManifest.h"
#include "AssetConverterLib_CAssetPackContext.h"
#include "AssetConverterLib_CAssetNormaliser.h"
#include "AssetConverterLib_CContentHash.h"
#include "AssetConverterLib_CConversionReport.h"
#include "AssetConverterLib_CVfsPaths.h"
#include "AssetConverterLib_CSkinWeightSolver.h"
#include "AssetConverterLib_SSkinWeightResult.h"
#include "AssetWorkbenchLib_CRigEditOperations.h"
#include "AssetWorkbenchLib_CAssetLoadControl.h"
#include "AssetWorkbenchLib_CRigEditSessionJob.h"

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

bool
IsLoadCancelled( void* context )
{
    return GUCEF_NULL != context && static_cast< const CAssetLoadControl* >( context )->IsCancelled();
}

void
ReportLoadProgress( void* context, Float32 fraction )
{
    if ( GUCEF_NULL != context )
        static_cast< CAssetLoadControl* >( context )->SetProgress( fraction * 0.8f );
}

/** The part of the progress of automatic weights that one submesh has */
struct SWeightProgress
{
    CAssetLoadControl* control;
    Float32 start;
    Float32 span;
};

bool
IsWeightSolveCancelled( void* context )
{
    return GUCEF_NULL != context && static_cast< const SWeightProgress* >( context )->control->IsCancelled();
}

void
ReportWeightProgress( void* context, Float32 fraction )
{
    if ( GUCEF_NULL == context )
        return;
    const SWeightProgress* progress = static_cast< const SWeightProgress* >( context );
    progress->control->SetProgress( progress->start + progress->span * fraction );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigEditSessionJob::CRigEditSessionJob( const CORE::CString& sourceVfsPath, const CORE::CString& assetPath, const CORE::CString& documentVfsPath )
    : CIAssetLoadJob()
    , m_kind( KIND_LOAD )
    , m_sourceVfsPath( sourceVfsPath )
    , m_assetPath( assetPath )
    , m_documentVfsPath( documentVfsPath )
    , m_problem()
    , m_importerName()
    , m_sourceSha256()
    , m_hadDocument( false )
    , m_history( GUCEF_NULL )
    , m_scene( GUCEF_NULL )
    , m_cookRequest()
    , m_cookResult()
    , m_probe( GUCEF_NULL )
    , m_weightScene( GUCEF_NULL )
    , m_weightSkin( -1 )
    , m_weightTargets()
    , m_weightAttach()
    , m_weightParameters()
    , m_weightSets()
    , m_weightOperations()
    , m_weightSummary()
    , m_exportDocument()
    , m_exportFolder()
    , m_exportedFiles()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigEditSessionJob::CRigEditSessionJob( const CPackAssetConverter::SRequest& cookRequest )
    : CIAssetLoadJob()
    , m_kind( KIND_COOK )
    , m_sourceVfsPath()
    , m_assetPath()
    , m_documentVfsPath()
    , m_problem()
    , m_importerName()
    , m_sourceSha256()
    , m_hadDocument( false )
    , m_history( GUCEF_NULL )
    , m_scene( GUCEF_NULL )
    , m_cookRequest( cookRequest )
    , m_cookResult()
    , m_probe( GUCEF_NULL )
    , m_weightScene( GUCEF_NULL )
    , m_weightSkin( -1 )
    , m_weightTargets()
    , m_weightAttach()
    , m_weightParameters()
    , m_weightSets()
    , m_weightOperations()
    , m_weightSummary()
    , m_exportDocument()
    , m_exportFolder()
    , m_exportedFiles()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigEditSessionJob::CRigEditSessionJob( const ASSETCONVERTER::CAssetScene& scene, Int32 skin, const CORE::CString::StringVector& targets, const CORE::CString& attach,
                                        const ASSETCONVERTER::SSkinWeightProblem::SParameters& parameters )
    : CIAssetLoadJob()
    , m_kind( KIND_WEIGHTS )
    , m_sourceVfsPath()
    , m_assetPath()
    , m_documentVfsPath()
    , m_problem()
    , m_importerName()
    , m_sourceSha256()
    , m_hadDocument( false )
    , m_history( GUCEF_NULL )
    , m_scene( GUCEF_NULL )
    , m_cookRequest()
    , m_cookResult()
    , m_probe( GUCEF_NULL )
    , m_weightScene( GUCEF_NEW ASSETCONVERTER::CAssetScene( scene ) )
    , m_weightSkin( skin )
    , m_weightTargets( targets )
    , m_weightAttach( attach )
    , m_weightParameters( parameters )
    , m_weightSets()
    , m_weightOperations()
    , m_weightSummary()
    , m_exportDocument()
    , m_exportFolder()
    , m_exportedFiles()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigEditSessionJob::~CRigEditSessionJob()
{GUCEF_TRACE;

    GUCEF_DELETE m_probe;
    m_probe = GUCEF_NULL;
    GUCEF_DELETE m_weightScene;
    m_weightScene = GUCEF_NULL;
    GUCEF_DELETE m_history;
    m_history = GUCEF_NULL;
    GUCEF_DELETE m_scene;
    m_scene = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CRigEditSessionJob::EKind
CRigEditSessionJob::GetKind( void ) const
{GUCEF_TRACE;

    return m_kind;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSessionJob::ReportsProgress( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSessionJob::Prepare( CAssetLoadControl& control )
{GUCEF_TRACE;

    if ( KIND_WEIGHTS == m_kind )
        return SolveWeights( control );
    if ( KIND_EXPORT == m_kind )
        return Export( control );
    return KIND_LOAD == m_kind ? Load( control ) : Cook( control );
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSessionJob::Load( CAssetLoadControl& control )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetConverterGlobal* global = ASSETCONVERTER::CAssetConverterGlobal::Instance();
    if ( GUCEF_NULL == global )
    {
        m_problem = "The asset converter is not available";
        return false;
    }
    ASSETCONVERTER::CAssetPluginRegistry& registry = global->GetPluginRegistry();

    // the model as a pack of its own: the folder it is in, with the model as the file asked for
    const CORE::CString source = ASSETCONVERTER::CVfsPaths::Normalize( m_sourceVfsPath );
    const CORE::CString name = ASSETCONVERTER::CVfsPaths::NameOf( source );
    ASSETCONVERTER::CAssetPackManifest manifest;
    manifest.id = "rigedit";
    manifest.title = manifest.id;
    manifest.source = "/" + ASSETCONVERTER::CVfsPaths::FolderOf( source );
    manifest.include.push_back( name );
    ASSETCONVERTER::CAssetPackContext context;
    if ( !context.Open( manifest ) )
    {
        m_problem = "The folder of " + source + " cannot be read";
        return false;
    }
    CORE::CString missing;
    if ( !context.AddRequestedFile( name, missing ) )
    {
        m_problem = "The model " + source + " cannot be read: " + missing;
        return false;
    }
    const CORE::CString vfsPath = context.ToVfsPath( name );

    // the importer of the converter that reads it; glTF by its own importer first
    GUCEF::vector< ASSETCONVERTER::TAssetImporterPtr > importers;
    registry.GetImporters( importers );
    ASSETCONVERTER::TAssetImporterPtr importer;
    for ( size_t i=0; i<importers.size() && importer.IsNULL(); ++i )
        if ( "gltf" == importers[ i ]->GetName() && importers[ i ]->CanImport( vfsPath, context ) )
            importer = importers[ i ];
    for ( size_t i=0; i<importers.size() && importer.IsNULL(); ++i )
        if ( importers[ i ]->CanImport( vfsPath, context ) )
            importer = importers[ i ];
    if ( importer.IsNULL() )
    {
        m_problem = "No importer of the converter reads " + name + ": its rig cannot be edited";
        return false;
    }
    m_importerName = importer->GetName();
    if ( !importer->IndexPack( context ) )
    {
        m_problem = "The " + m_importerName + " importer cannot index the folder of " + name;
        return false;
    }

    ASSETCONVERTER::CAssetScene* base = GUCEF_NEW ASSETCONVERTER::CAssetScene();
    importer->GetDefaultSettings( base->settings );
    ASSETCONVERTER::CConversionReport report;
    report.SelectAsset( name );
    report.SetCancellationCheck( &IsLoadCancelled, &control );
    report.SetProgressSink( &ReportLoadProgress, &control );
    const bool imported = importer->Import( vfsPath, context, *base, report );
    report.SetCancellationCheck( GUCEF_NULL, GUCEF_NULL );
    report.SetProgressSink( GUCEF_NULL, GUCEF_NULL );
    if ( !imported || control.IsCancelled() )
    {
        m_problem = control.IsCancelled() ? CORE::CString( "Cancelled" ) : "The " + m_importerName + " importer cannot read " + name;
        GUCEF_DELETE base;
        return false;
    }
    // the coordinates of the document are those of the normalised scene, as the converter's post-processor gets it
    if ( !ASSETCONVERTER::CAssetNormaliser::Normalise( *base, report ) )
    {
        m_problem = "The model " + name + " cannot be normalised";
        GUCEF_DELETE base;
        return false;
    }
    m_sourceSha256 = ASSETCONVERTER::CContentHash::HashFile( vfsPath );
    control.SetProgress( 0.85f );

    // the document of the model, or a new one made against this import
    ASSETCONVERTER::CRigEditDocument document;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    m_hadDocument = !m_documentVfsPath.IsNULLOrEmpty() && vfs.FileExists( m_documentVfsPath );
    if ( m_hadDocument )
    {
        CORE::CString problem;
        if ( !document.Load( m_documentVfsPath, problem ) )
        {
            m_problem = "The rig edit document " + m_documentVfsPath + " cannot be used: " + problem;
            GUCEF_DELETE base;
            return false;
        }
    }
    else
    {
        document.SetAsset( m_assetPath );
        document.SetBase( *base, m_sourceSha256, base->skins.empty() ? -1 : 0 );
    }

    CRigEditHistory* history = GUCEF_NEW CRigEditHistory();
    ASSETCONVERTER::CAssetScene* scene = GUCEF_NEW ASSETCONVERTER::CAssetScene();
    CORE::CString problem;
    const bool reset = history->Reset( *base, document, *scene, problem );
    GUCEF_DELETE base;
    if ( !reset )
    {
        m_problem = "The rig edit document cannot be applied: " + problem;
        GUCEF_DELETE history;
        GUCEF_DELETE scene;
        return false;
    }
    m_history = history;
    m_scene = scene;
    control.SetProgress( 0.9f );

    // the surface the bone tools pick and fit on: the geometry does not change by rig edits, so it is made once
    CRigSurfaceProbe* probe = GUCEF_NEW CRigSurfaceProbe();
    CORE::CString probeProblem;
    if ( probe->Build( *scene, probeProblem ) )
    {
        m_probe = probe;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CRigEditSessionJob: The surface of " << source << " for the bone tools: " << probe->GetTriangleCount() << " triangles, "
            << probe->GetSourceVertexCount() << " vertices, " << probe->GetWeldedVertexCount() << " after welding by position" );
    }
    else
    {
        GUCEF_DELETE probe;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CRigEditSessionJob: The bone tools cannot work on " << source << ": " << probeProblem );
    }
    control.SetProgress( 1.0f );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CRigEditSessionJob: Read " << source << " with the " << m_importerName << " importer: " << (UInt32) scene->nodes.size() << " nodes, "
        << (UInt32) scene->skins.size() << " skins; " << ( m_hadDocument ? "the rig edit document " + m_documentVfsPath + " applies " + CORE::UInt32ToString( history->GetCursor() ) + " operations"
                                                                          : CORE::CString( "no rig edit document yet" ) ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSessionJob::SolveWeights( CAssetLoadControl& control )
{GUCEF_TRACE;

    m_weightSets.clear();
    m_weightOperations.clear();
    if ( GUCEF_NULL == m_weightScene || m_weightSkin < 0 || m_weightSkin >= (Int32) m_weightScene->skins.size() )
    {
        m_problem = "The model has no skeleton to weight";
        return false;
    }
    const ASSETCONVERTER::CAssetScene& scene = *m_weightScene;
    GUCEF::vector< UInt32 > meshes, subMeshes;
    CRigEditOperations::GetWeightedSubMeshes( scene, m_weightSkin, meshes, subMeshes );
    if ( meshes.empty() )
    {
        m_problem = "The model has no mesh to weight";
        return false;
    }
    // every joint of the skin, for a submesh that nothing skins yet: it gets weights for all of them
    CORE::CString::StringVector allJoints;
    const ASSETCONVERTER::CAssetSkin& skin = scene.skins[ m_weightSkin ];
    for ( size_t j=0; j<skin.joints.size(); ++j )
        allJoints.push_back( scene.nodes[ skin.joints[ j ] ].name );

    ASSETCONVERTER::CSkinWeightSolver solver;
    SWeightProgress progress;
    progress.control = &control;
    progress.start = 0.0f;
    progress.span = 1.0f;
    solver.SetControl( &IsWeightSolveCancelled, &ReportWeightProgress, &progress );
    UInt32 vertices = 0, core = 0, band = 0, hidden = 0;
    for ( size_t i=0; i<meshes.size(); ++i )
    {
        progress.start = (Float32) i / (Float32) meshes.size();
        progress.span = 1.0f / (Float32) meshes.size();
        const ASSETCONVERTER::CAssetSubMesh& subMesh = scene.meshes[ meshes[ i ] ].subMeshes[ subMeshes[ i ] ];
        const bool skinned = subMesh.IsSkinned();
        const CORE::CString::StringVector& targets = skinned ? m_weightTargets : allJoints;
        const CORE::CString attach = skinned ? m_weightAttach : CORE::CString::Empty;
        ASSETCONVERTER::SSkinWeightProblem problem;
        problem.parameters = m_weightParameters;
        CORE::CString problemText;
        if ( !ASSETCONVERTER::CSkinWeightSolver::BuildProblem( scene, m_weightSkin, meshes[ i ], subMeshes[ i ], targets, attach, problem, problemText ) )
        {
            m_problem = "The weights of mesh " + CORE::UInt32ToString( meshes[ i ] ) + " cannot be set up: " + problemText;
            return false;
        }
        ASSETCONVERTER::SSkinWeightResult result;
        if ( !solver.Solve( problem, result ) )
        {
            m_problem = control.IsCancelled() ? CORE::CString( "Cancelled" ) : "The weights of mesh " + CORE::UInt32ToString( meshes[ i ] ) + " cannot be solved: " + result.problem;
            return false;
        }
        if ( 0 == result.weightSet.GetVertexCount() )
            continue;
        m_weightSets.push_back( result.weightSet );
        m_weightOperations.push_back( CRigEditOperations::MakeAutoWeights( meshes[ i ], subMeshes[ i ], targets, attach, m_weightParameters ) );
        vertices += result.weightSet.GetVertexCount();
        core += result.coreVertexCount;
        band += result.bandVertexCount;
        hidden += result.hiddenVertexCount;
    }
    control.SetProgress( 1.0f );
    if ( m_weightSets.empty() )
    {
        m_problem = "No vertex lies near the bones: there is nothing to weight";
        return false;
    }
    m_weightSummary = CORE::UInt32ToString( vertices ) + " vertices weighted (" + CORE::UInt32ToString( core ) + " in the region, " + CORE::UInt32ToString( band ) +
                      " in the blend band" + ( hidden > 0 ? ", " + CORE::UInt32ToString( hidden ) + " saw no bone and took the nearest" : CORE::CString::Empty ) +
                      ") in " + CORE::UInt32ToString( (UInt32) m_weightSets.size() ) + ( 1 == m_weightSets.size() ? " submesh" : " submeshes" );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CRigEditSessionJob: Automatic weights for " << (UInt32) m_weightTargets.size() << " bones: " << m_weightSummary );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSessionJob::Cook( CAssetLoadControl& control )
{GUCEF_TRACE;

    if ( !CPackAssetConverter::Convert( m_cookRequest, m_cookResult, &control ) )
    {
        m_problem = m_cookResult.problem.IsNULLOrEmpty() ? CORE::CString( "The conversion failed" ) : m_cookResult.problem;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CIAssetLoadJob::EStepResult
CRigEditSessionJob::Step( void )
{GUCEF_TRACE;

    // what is shown is made by the session and the joint edit tool on the thread of the renderer when the job has ended
    return STEP_DONE;
}

/*-------------------------------------------------------------------------*/

void
CRigEditSessionJob::Discard( void )
{GUCEF_TRACE;

    GUCEF_DELETE m_probe;
    m_probe = GUCEF_NULL;
    GUCEF_DELETE m_history;
    m_history = GUCEF_NULL;
    GUCEF_DELETE m_scene;
    m_scene = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigEditSessionJob::GetProblem( void ) const
{GUCEF_TRACE;

    return m_problem;
}

/*-------------------------------------------------------------------------*/

CRigSurfaceProbe*
CRigEditSessionJob::TakeProbe( void )
{GUCEF_TRACE;

    CRigSurfaceProbe* probe = m_probe;
    m_probe = GUCEF_NULL;
    return probe;
}

/*-------------------------------------------------------------------------*/

const CRigEditSessionJob::TWeightSetVector&
CRigEditSessionJob::GetWeightSets( void ) const
{GUCEF_TRACE;

    return m_weightSets;
}

/*-------------------------------------------------------------------------*/

const CRigEditSessionJob::TOperationVector&
CRigEditSessionJob::GetWeightOperations( void ) const
{GUCEF_TRACE;

    return m_weightOperations;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigEditSessionJob::GetWeightSummary( void ) const
{GUCEF_TRACE;

    return m_weightSummary;
}

/*-------------------------------------------------------------------------*/

void
CRigEditSessionJob::TakeResult( CRigEditHistory*& history, ASSETCONVERTER::CAssetScene*& scene )
{GUCEF_TRACE;

    history = m_history;
    scene = m_scene;
    m_history = GUCEF_NULL;
    m_scene = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigEditSessionJob::GetImporterName( void ) const
{GUCEF_TRACE;

    return m_importerName;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigEditSessionJob::GetSourceSha256( void ) const
{GUCEF_TRACE;

    return m_sourceSha256;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSessionJob::HasLoadedDocument( void ) const
{GUCEF_TRACE;

    return m_hadDocument;
}

/*-------------------------------------------------------------------------*/

const CPackAssetConverter::SRequest&
CRigEditSessionJob::GetCookRequest( void ) const
{GUCEF_TRACE;

    return m_cookRequest;
}

/*-------------------------------------------------------------------------*/

const CPackAssetConverter::SResult&
CRigEditSessionJob::GetCookResult( void ) const
{GUCEF_TRACE;

    return m_cookResult;
}

/*-------------------------------------------------------------------------*/

CRigEditSessionJob::CRigEditSessionJob( const CPackAssetConverter::SRequest& exportRequest, const ASSETCONVERTER::CRigEditDocument& document, const CORE::CString& destinationVfsFolder )
    : CIAssetLoadJob()
    , m_kind( KIND_EXPORT )
    , m_sourceVfsPath()
    , m_assetPath()
    , m_documentVfsPath()
    , m_problem()
    , m_importerName()
    , m_sourceSha256()
    , m_hadDocument( false )
    , m_history( GUCEF_NULL )
    , m_scene( GUCEF_NULL )
    , m_cookRequest( exportRequest )
    , m_cookResult()
    , m_probe( GUCEF_NULL )
    , m_weightScene( GUCEF_NULL )
    , m_weightSkin( -1 )
    , m_weightTargets()
    , m_weightAttach()
    , m_weightParameters()
    , m_weightSets()
    , m_weightOperations()
    , m_weightSummary()
    , m_exportDocument( document.GetTree() )
    , m_exportFolder( destinationVfsFolder )
    , m_exportedFiles()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CRigEditSessionJob::Export( CAssetLoadControl& control )
{GUCEF_TRACE;

    ASSETCONVERTER::CRigEditDocument document;
    if ( !document.SetTree( m_exportDocument, m_problem ) )
        return false;
    document.SetAsset( m_cookRequest.assetPath );
    const CORE::CString intermediate = "/" + CPackAssetConverter::GetCacheMountPoint( m_cookRequest ) + "/intermediate";
    const CORE::CString documentPath = intermediate + "/" + ASSETCONVERTER::CRigEditDocument::GetDocumentPath( m_cookRequest.assetPath );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( intermediate );
    if ( !document.Save( documentPath ) )
    {
        m_problem = "The rig edit document of the export cannot be written to " + documentPath;
        return false;
    }
    if ( !CPackAssetConverter::Convert( m_cookRequest, m_cookResult, &control ) )
    {
        m_problem = m_cookResult.problem.IsNULLOrEmpty() ? CORE::CString( "The conversion failed" ) : m_cookResult.problem;
        return false;
    }
    // the glTF with its buffer and textures: everything of the intermediate that is not a description of the conversion
    VFS::CVFS::TStringVector files;
    if ( !vfs.GetFileList( files, intermediate, true, true, CORE::CString::Empty ) )
    {
        m_problem = "The converted files cannot be listed";
        return false;
    }
    const CORE::CString prefix = ASSETCONVERTER::CVfsPaths::Normalize( intermediate ) + "/";
    // the glTF says which files it needs: the pictures that were taken out of the source for the conversion are not among them
    CORE::CString model;
    for ( size_t i=0; i<files.size(); ++i )
    {
        if ( "gltf" != ASSETCONVERTER::CVfsPaths::ExtensionOf( files[ i ] ).Lowercase() )
            continue;
        CORE::CString path = ASSETCONVERTER::CVfsPaths::Normalize( files[ i ] );
        if ( 0 != path.HasSubstr( prefix, true ) )
            path = prefix + path;
        CORE::CDynamicBuffer buffer;
        if ( vfs.LoadFile( buffer, "/" + path, "rb" ) && buffer.GetDataSize() > 0 )
        {
            const char* bytes = static_cast< const char* >( buffer.GetConstBufferPtr() );
            GUCEF::vector< char > text( bytes, bytes + buffer.GetDataSize() );
            text.push_back( '\0' );
            model += CORE::CString( &text[ 0 ], (UInt32) text.size(), true );
        }
    }
    bool hasModel = false;
    for ( size_t i=0; i<files.size(); ++i )
    {
        CORE::CString relative = ASSETCONVERTER::CVfsPaths::Normalize( files[ i ] );
        if ( 0 == relative.HasSubstr( prefix, true ) )
            relative = relative.SubstrToIndex( prefix.Length(), false );
        const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( relative ).Lowercase();
        if ( relative.IsNULLOrEmpty() || "json" == extension || "tmp" == extension ||
             ( 0 == relative.HasSubstr( "embedded/", true ) && model.HasSubstr( relative, true ) < 0 ) )
            continue;
        const CORE::CString target = ASSETCONVERTER::CVfsPaths::Join( m_exportFolder, relative );
        if ( relative.HasChar( '/', true ) >= 0 )
            vfs.CreateDir( "/" + ASSETCONVERTER::CVfsPaths::FolderOf( target ) );
        if ( !vfs.CopyFileContent( "/" + prefix + relative, "/" + ASSETCONVERTER::CVfsPaths::Normalize( target ), true ) )
        {
            m_problem = "The file " + relative + " cannot be written to the export folder";
            return false;
        }
        if ( "gltf" == extension || "glb" == extension )
        {
            m_exportedFiles.insert( m_exportedFiles.begin(), relative );
            hasModel = true;
        }
        else
            m_exportedFiles.push_back( relative );
    }
    if ( !hasModel )
    {
        m_problem = "The conversion made no glTF file";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CRigEditSessionJob::GetExportedFiles( void ) const
{GUCEF_TRACE;

    return m_exportedFiles;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigEditSessionJob::GetExportFolder( void ) const
{GUCEF_TRACE;

    return m_exportFolder;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
