/*
 *  AssetStoreConverterHook_TestApp: Test application for the converter hook of the primary asset store (AssetStoreConverterHook)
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
#include <string.h>

#ifndef GUCEF_TESTFW_H
#include "gucef_test_framework.h"
#define GUCEF_TESTFW_H
#endif /* GUCEF_TESTFW_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef TESTHOOKSUPPORT_H
#include "TestHookSupport.h"
#define TESTHOOKSUPPORT_H
#endif /* TESTHOOKSUPPORT_H ? */

#include "TestHookRigEditRealData.h"

using namespace GUCEF;
using namespace GUCEF::CORE;
using namespace GUCEF::ASSETCONVERTER;
using namespace HOOKTEST;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#undef ERRORHERE
#undef ASSERT_TRUE
#undef ASSERT_FALSE
#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

const char* const RealDataPluginGroup = "AssetStoreConverterHookRigEditRealData";
const char* const MountName = "HookTest_rigedit_realdata";
const char* const MountPoint = "rigrealdata";

bool
LoadPlugin( const CString& name )
{
    #ifdef GUCEF_DEBUG_MODE
    const CString first = "$MODULEDIR$/" + name + "_d";
    const CString second = "$MODULEDIR$/" + name;
    #else
    const CString first = "$MODULEDIR$/" + name;
    const CString second = "$MODULEDIR$/" + name + "_d";
    #endif
    CPluginControl& pluginControl = CCoreGlobal::Instance()->GetPluginControl();
    if ( pluginControl.AddPluginFromDir( first, RealDataPluginGroup, true ) )
        return true;
    return pluginControl.AddPluginFromDir( second, RealDataPluginGroup, true );
}

MATH::TFloat32Vector3D
BindOf( const CAssetSkin& skin, size_t joint )
{
    return skin.inverseBindMatrices[ joint ].Inverse().GetTranslation();
}

Int32
JointOfName( const CAssetScene& scene, const CAssetSkin& skin, const CString& name )
{
    for ( size_t j=0; j<skin.joints.size(); ++j )
        if ( scene.nodes[ skin.joints[ j ] ].name == name )
            return (Int32) j;
    return -1;
}

bool
Near3( const MATH::TFloat32Vector3D& a, const MATH::TFloat32Vector3D& b, Float32 tolerance )
{
    return fabs( a.x - b.x ) <= tolerance && fabs( a.y - b.y ) <= tolerance && fabs( a.z - b.z ) <= tolerance;
}

void
WriteJoint( CDataNode& op, const char* name, const MATH::TFloat32Vector3D& position )
{
    CDataNode* joint = op.FindOrAddChild( "joints", GUCEF_DATATYPE_ARRAY )->AddChild( CString::Empty, GUCEF_DATATYPE_OBJECT );
    joint->SetAttribute( "name", name );
    MATH::TFloat32Transform3D transform;
    transform.position = MATH::TFloat32Transform3D::TPositionVector( position.x, position.y, position.z );
    CRigEditDocument::WriteTransform( transform, *joint->AddChild( "bindWorld", GUCEF_DATATYPE_OBJECT ) );
}

/** Whether the bytes of the file of the VFS hold the text */
bool
FileHoldsText( const CString& vfsPath, const CString& text )
{
    CDynamicBuffer content;
    if ( !ReadVfsFile( vfsPath, content ) )
        return false;
    const UInt32 length = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    const char* bytes = static_cast< const char* >( content.GetConstBufferPtr() );
    for ( UInt32 i=0; length > 0 && i+length<=content.GetDataSize(); ++i )
        if ( 0 == memcmp( bytes + i, text.C_String(), length ) )
            return true;
    return false;
}

/** The weights of every vertex of every skinned submesh sum to 1 and name joints of the skin */
bool
WeightsAreSound( const CAssetScene& scene, UInt32 jointCount, UInt32& vertices )
{
    vertices = 0;
    for ( size_t m=0; m<scene.meshes.size(); ++m )
    {
        for ( size_t s=0; s<scene.meshes[ m ].subMeshes.size(); ++s )
        {
            const CAssetSubMesh& subMesh = scene.meshes[ m ].subMeshes[ s ];
            const UInt32 influences = subMesh.influencesPerVertex;
            if ( 0 == influences || subMesh.weights.empty() )
                continue;
            for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
            {
                Float32 sum = 0.0f;
                for ( UInt32 k=0; k<influences; ++k )
                {
                    const size_t i = (size_t) v * influences + k;
                    if ( subMesh.weights[ i ] > 0.0f && subMesh.joints[ i ] >= jointCount )
                        return false;
                    sum += subMesh.weights[ i ];
                }
                if ( fabs( sum - 1.0f ) > 1e-3f )
                    return false;
                ++vertices;
            }
        }
    }
    return true;
}

bool
ImportScene( const CAssetPackManifest& manifest, const CString& vfsPath, CAssetScene& scene, CConversionReport& report )
{
    TAssetImporterPtr importer;
    if ( !CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "gltf", importer ) )
        return false;
    CAssetPackContext context;
    if ( !context.Open( manifest ) )
        return false;
    scene = CAssetScene();
    scene.name = CVfsPaths::StemOf( vfsPath );
    report.SelectAsset( CVfsPaths::NameOf( vfsPath ) );
    return importer->Import( vfsPath, context, scene, report ) && CAssetNormaliser::Normalise( scene, report );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformHookRigEditRealDataTests( void )
{
    const CString modelPath = GetEnv( "GUCEF_TEST_RIGEDIT_GLTF" );
    if ( modelPath.IsNULLOrEmpty() || !FileExists( modelPath ) )
        return;

    GUCEF_TESTFW_SUITE_SCOPE( "ConverterHook.RigEditRealData" );

    GUCEF_TESTFW_TESTCASE( "Real data (opt-in): a two-bone chain added by a rig edit document goes through the real glTF importer, the rig edit post-processor and the real Ogre cooker" )
        try
        {
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            CAssetPluginRegistry& plugins = CAssetConverterGlobal::Instance()->GetPluginRegistry();
            TAssetCookerPtr cooker;
            if ( !plugins.TryGetCooker( "ogre", cooker ) )
                LoadPlugin( "assetcookerOGRE" );
            ASSERT_TRUE( plugins.TryGetCooker( "ogre", cooker ) );

            // a fresh work folder with a copy of the model: the original is never touched
            CString workDir = GetEnv( "GUCEF_TEST_RIGEDIT_WORKDIR" );
            if ( workDir.IsNULLOrEmpty() )
                workDir = CombinePath( TempDir(), "AssetStoreConverterHook_TestApp_rigedit_realdata" );
            if ( DirExists( workDir ) )
                DeleteDir( workDir, true );
            CreateDirs( CombinePath( workDir, "src" ) );
            CreateDirs( CombinePath( workDir, "licences" ) );
            const CString assetPath = ExtractFilename( modelPath );
            ASSERT_TRUE( CopyFile( modelPath, CombinePath( CombinePath( workDir, "src" ), assetPath ), true ) );
            vfs.UnmountArchiveByName( MountName );
            ASSERT_TRUE( vfs.AddRoot( workDir, MountName, true, false, MountPoint ) );
            const CString root = MountPoint;

            CLicenceRecord licence;
            licence.id = "realdata";
            licence.store = "Local test";
            licence.product = "Real data rig edit check";
            licence.licenceName = "Owned test data";
            licence.seats = 1;
            CDataNode licenceNode( "licence", GUCEF_DATATYPE_OBJECT );
            licence.Serialize( licenceNode );
            ASSERT_TRUE( CCanonicalJson::Store( root + "/licences/realdata.licence.json", licenceNode ) );
            ASSERT_TRUE( WriteVfsFile( root + "/pack.assetpack.json", CString( "{ \"id\": \"rigrealdata\", \"title\": \"Rig edit real data\", \"store\": \"Local test\", "
                "\"licenceRecord\": \"realdata\", \"licenceFolder\": \"licences\", \"source\": \"src\", \"importer\": \"auto\", "
                "\"cookTargets\": [ \"ogre\" ], \"cookProfiles\": [ { \"name\": \"desktop\" } ] }" ) ) );
            CAssetPackManifest manifest;
            ASSERT_TRUE( manifest.Load( root + "/pack.assetpack.json" ) );
            const CString intermediate = manifest.GetIntermediatePath();

            // the model as the post-processor will see it: imported and normalised
            CAssetScene source;
            CConversionReport inspectReport;
            const UInt64 inspectStart = MT::PrecisionTickCount();
            ASSERT_TRUE( ImportScene( manifest, root + "/src/" + assetPath, source, inspectReport ) );
            const UInt32 inspectMs = (UInt32) MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - inspectStart );
            const bool rigged = !source.skins.empty();
            const UInt32 sourceJoints = rigged ? (UInt32) source.skins[ 0 ].joints.size() : 0;

            // the document: a two-bone chain that continues the attach bone; an unrigged model gets a root bone at its middle first
            CRigEditDocument document;
            document.SetAsset( assetPath );
            document.SetBase( source, CContentHash::HashFile( root + "/src/" + assetPath ), rigged ? 0 : -1 );
            CString attach = GetEnv( "GUCEF_TEST_RIGEDIT_ATTACH" );
            MATH::TFloat32Vector3D start( 0.0f, 0.0f, 0.0f );
            MATH::TFloat32Vector3D step( 0.0f, 0.0f, -0.05f );
            if ( rigged )
            {
                const CAssetSkin& skin = source.skins[ 0 ];
                Int32 joint = attach.IsNULLOrEmpty() ? (Int32) skin.joints.size() - 1 : JointOfName( source, skin, attach );
                ASSERT_TRUE( joint >= 0 );
                if ( joint < 0 )
                    joint = (Int32) skin.joints.size() - 1;
                attach = source.nodes[ skin.joints[ joint ] ].name;
                start = BindOf( skin, (size_t) joint );
                const Int32 parentNode = source.nodes[ skin.joints[ joint ] ].parent;
                for ( size_t j=0; parentNode >= 0 && j<skin.joints.size(); ++j )
                {
                    if ( (Int32) skin.joints[ j ] != parentNode )
                        continue;
                    const MATH::TFloat32Vector3D along = start - BindOf( skin, j );
                    if ( along.GetLength() > 1e-4f )
                        step = along;
                }
            }
            else
            {
                Float32 low[ 3 ] = { 1e30f, 1e30f, 1e30f };
                Float32 high[ 3 ] = { -1e30f, -1e30f, -1e30f };
                for ( size_t m=0; m<source.meshes.size(); ++m )
                    for ( size_t s=0; s<source.meshes[ m ].subMeshes.size(); ++s )
                    {
                        const CAssetSubMesh::TFloatVector& positions = source.meshes[ m ].subMeshes[ s ].positions;
                        for ( size_t p=0; p+2<positions.size(); p+=3 )
                            for ( UInt32 a=0; a<3; ++a )
                            {
                                low[ a ] = positions[ p+a ] < low[ a ] ? positions[ p+a ] : low[ a ];
                                high[ a ] = positions[ p+a ] > high[ a ] ? positions[ p+a ] : high[ a ];
                            }
                    }
                start = MATH::TFloat32Vector3D( 0.5f * ( low[ 0 ] + high[ 0 ] ), 0.5f * ( low[ 1 ] + high[ 1 ] ), 0.5f * ( low[ 2 ] + high[ 2 ] ) );
                attach = "RG3_Root";
                CDataNode* rootOp = document.AddOperation( CRigEditDocument::OpAddBone );
                rootOp->SetAttribute( "name", attach );
                MATH::TFloat32Transform3D transform;
                transform.position = MATH::TFloat32Transform3D::TPositionVector( start.x, start.y, start.z );
                CRigEditDocument::WriteTransform( transform, *rootOp->AddChild( "bindWorld", GUCEF_DATATYPE_OBJECT ) );
            }
            const MATH::TFloat32Vector3D first = start + step;
            const MATH::TFloat32Vector3D second = start + step * 2.0f;
            CDataNode* chain = document.AddOperation( CRigEditDocument::OpAddChain );
            chain->SetAttribute( "attach", attach );
            chain->SetAttribute( "role", "test.chain" );
            WriteJoint( *chain, "RG3_Tail_01", first );
            WriteJoint( *chain, "RG3_Tail_02", second );
            const CString documentPath = CRigEditPostProcessor::GetDocumentPath( intermediate, assetPath );
            ASSERT_TRUE( document.Save( documentPath ) );

            // the conversion and the cook through the real plugins
            CAssetPipeline pipeline;
            CConversionReport report;
            const UInt64 runStart = MT::PrecisionTickCount();
            ASSERT_TRUE( pipeline.RunPack( manifest, CAssetPipelineOptions(), report ) );
            const UInt32 runMs = (UInt32) MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - runStart );
            const CConversionReportEntry* entry = report.FindEntry( assetPath );
            ASSERT_TRUE( GUCEF_NULL != entry && !entry->HasErrors() );

            // the sidecar: the chain applied, its role
            CDataNode sidecar;
            ASSERT_TRUE( CCanonicalJson::Load( CConversionSidecar::GetPath( intermediate, assetPath ), sidecar ) );
            const CDataNode* rig = sidecar.FindChild( "rig" );
            const CDataNode* edits = GUCEF_NULL != rig ? rig->FindChild( "edits" ) : GUCEF_NULL;
            const CDataNode* roles = GUCEF_NULL != rig ? rig->FindChild( "roles" ) : GUCEF_NULL;
            const UInt32 operations = rigged ? 1 : 2;
            ASSERT_TRUE( GUCEF_NULL != edits && operations == edits->GetAttributeValueOrChildValueByName( "applied" ).AsUInt32() &&
                         0 == edits->GetAttributeValueOrChildValueByName( "skipped" ).AsUInt32() );
            ASSERT_TRUE( GUCEF_NULL != roles && "test.chain" == roles->GetAttributeValueOrChildValueByName( "RG3_Tail_02" ).AsString() );

            // the intermediate glTF read back by the importer: the new joints with the binds of the document, every weight sound
            CAssetCacheEntry cache;
            ASSERT_TRUE( cache.Load( CAssetCacheEntry::GetEntryPath( intermediate, assetPath ) ) );
            CString gltfPath;
            for ( size_t f=0; f<cache.files.size(); ++f )
                if ( !cache.files[ f ].IsCooked() && ( cache.files[ f ].path.EndsWith( ".gltf" ) || cache.files[ f ].path.EndsWith( ".glb" ) ) )
                    gltfPath = cache.files[ f ].path;
            ASSERT_TRUE( !gltfPath.IsNULLOrEmpty() );
            CAssetScene back;
            CConversionReport backReport;
            ASSERT_TRUE( ImportScene( manifest, gltfPath, back, backReport ) );
            ASSERT_TRUE( !back.skins.empty() );
            UInt32 backJoints = 0;
            UInt32 weighted = 0;
            bool bindsKept = false;
            bool soundWeights = false;
            if ( !back.skins.empty() )
            {
                const CAssetSkin& skin = back.skins[ 0 ];
                backJoints = (UInt32) skin.joints.size();
                const Int32 tail1 = JointOfName( back, skin, "RG3_Tail_01" );
                const Int32 tail2 = JointOfName( back, skin, "RG3_Tail_02" );
                bindsKept = tail1 >= 0 && tail2 >= 0 && Near3( BindOf( skin, (size_t) tail1 ), first, 1e-4f ) && Near3( BindOf( skin, (size_t) tail2 ), second, 1e-4f );
                soundWeights = WeightsAreSound( back, backJoints, weighted );
            }
            const UInt32 expectedJoints = rigged ? sourceJoints + 2 : 4;
            ASSERT_TRUE( expectedJoints == backJoints && bindsKept && soundWeights );

            // the cooked files: a skeleton that names the new bones, and the mesh
            VFS::CVFS::TStringVector files;
            vfs.GetFileList( files, root, true, true, CString::Empty, GUCEF_UINT32MAX );
            CString skeletonPath;
            CString meshPath;
            for ( size_t f=0; f<files.size(); ++f )
            {
                if ( files[ f ].EndsWith( ".skeleton" ) )
                    skeletonPath = files[ f ];
                if ( files[ f ].EndsWith( ".mesh" ) )
                    meshPath = files[ f ];
            }
            ASSERT_TRUE( !skeletonPath.IsNULLOrEmpty() && !meshPath.IsNULLOrEmpty() );
            const bool cookedNames = !skeletonPath.IsNULLOrEmpty() && FileHoldsText( skeletonPath, "RG3_Tail_01" ) && FileHoldsText( skeletonPath, "RG3_Tail_02" );
            ASSERT_TRUE( cookedNames );

            const UInt64 skeletonBytes = skeletonPath.IsNULLOrEmpty() ? 0 : vfs.GetFileSize( skeletonPath );
            const UInt64 meshBytes = meshPath.IsNULLOrEmpty() ? 0 : vfs.GetFileSize( meshPath );
            GUCEF_LOG( LOGLEVEL_IMPORTANT, "RigEditRealData: " << assetPath << ( rigged ? " (rigged" : " (no skin" ) << ", " << sourceJoints << " joints): chain on " << attach <<
                " applied; intermediate re-imported with " << backJoints << " joints, binds kept " << ( bindsKept ? "yes" : "no" ) << ", " << weighted <<
                " weighted vertices sound " << ( soundWeights ? "yes" : "no" ) << "; cooked skeleton " << skeletonPath << " (" << skeletonBytes <<
                " bytes) names the new bones " << ( cookedNames ? "yes" : "no" ) << ", mesh " << meshPath << " (" << meshBytes << " bytes); inspect " <<
                inspectMs << " ms, convert and cook " << runMs << " ms; report items: " << entry->items.size() );
            for ( size_t i=0; GUCEF_NULL != entry && i<entry->items.size(); ++i )
                if ( REPORTITEM_INFO != entry->items[ i ].kind )
                    GUCEF_LOG( LOGLEVEL_IMPORTANT, "RigEditRealData: report: " << entry->items[ i ].source << ": " << entry->items[ i ].subject << ": " << entry->items[ i ].message );
            vfs.UnmountArchiveByName( MountName );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
    CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( RealDataPluginGroup );
}

/*-------------------------------------------------------------------------*/
