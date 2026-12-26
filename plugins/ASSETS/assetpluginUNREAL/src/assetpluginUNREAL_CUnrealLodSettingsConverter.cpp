/*
 *  assetpluginUNREAL: Applies the LOD settings that a skeletal mesh names to the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLODSETTINGSCONVERTER_H
#include "assetpluginUNREAL_CUnrealLodSettingsConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLODSETTINGSCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLODSETTINGSCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHLODSETTINGSREADER_H
#include "assetpluginUNREAL_CUnrealSkeletalMeshLodSettingsReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHLODSETTINGSREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHLODSETTINGSREADER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETREFERENCE_H
#include "AssetConverterLib_CAssetReference.h"
#define ASSETCONVERTERLIB_CASSETREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETREFERENCE_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The index of the bone of the reference skeleton with the name, -1 for none */
Int32
FindBone( const CUnrealReferenceSkeleton& skeleton, const CORE::CString& name )
{GUCEF_TRACE;

    const CUnrealReferenceSkeleton::TBoneVector& bones = skeleton.GetBones();
    for ( size_t b=0; b<bones.size(); ++b )
        if ( bones[ b ].name == name )
            return (Int32) b;
    return -1;
}

/** Whether 'ancestor' is the bone itself or a bone above it */
bool
IsBelowOrEqual( const CUnrealReferenceSkeleton& skeleton, Int32 bone, Int32 ancestor )
{GUCEF_TRACE;

    const CUnrealReferenceSkeleton::TBoneVector& bones = skeleton.GetBones();
    for ( Int32 b = bone; b >= 0; b = bones[ (size_t) b ].parent )
        if ( b == ancestor )
            return true;
    return false;
}

}

/*-------------------------------------------------------------------------*/

void
CUnrealLodSettingsConverter::FindRemovedBones( const CORE::CDataNode& group, const CUnrealReferenceSkeleton& skeleton, CORE::CString::StringVector& removed, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    removed.clear();
    const CUnrealReferenceSkeleton::TBoneVector& bones = skeleton.GetBones();
    const CORE::CDataNode* list = group.FindChild( "bones" );
    if ( GUCEF_NULL == list || 0 == list->GetNrOfDirectChildNodes() )
        return;
    const bool keep = "keep" == group.GetAttributeValue( "boneFilterAction" ).AsString();

    // the bones the entries name, and whether each keeps itself out of the action
    GUCEF::vector< Int32 > named;
    GUCEF::vector< bool > excludeSelf;
    for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        const CORE::CString name = entry->GetAttributeValue( "bone" ).AsString();
        const Int32 bone = FindBone( skeleton, name );
        if ( bone < 0 )
        {
            notes.push_back( "the bone filter names the bone " + name + ", which the skeleton of the mesh does not have" );
            continue;
        }
        named.push_back( bone );
        excludeSelf.push_back( entry->GetAttributeValue( "excludeSelf" ).AsBool() );
    }

    for ( size_t b=0; b<bones.size(); ++b )
    {
        bool hit = false;
        for ( size_t n=0; n<named.size() && !hit; ++n )
        {
            if ( (Int32) b == named[ n ] )
                hit = !excludeSelf[ n ];
            else
                hit = IsBelowOrEqual( skeleton, (Int32) b, named[ n ] );
        }
        bool removeIt = hit;
        if ( keep )
        {
            // a bone stays when it is listed, below a listed bone or the ancestor of one
            bool stays = hit;
            for ( size_t n=0; n<named.size() && !stays; ++n )
                stays = IsBelowOrEqual( skeleton, named[ n ], (Int32) b );
            removeIt = !stays;
        }
        if ( removeIt )
            removed.push_back( bones[ b ].name );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealLodSettingsConverter::ApplyToScene( const CORE::CDataNode& settings, const CUnrealReferenceSkeleton& skeleton, const CORE::CString& subject, UInt32 rootNode, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    const CORE::CDataNode* groups = settings.FindChild( "groups" );
    const UInt32 groupCount = GUCEF_NULL == groups ? 0 : (UInt32) groups->GetNrOfDirectChildNodes();
    scene.m_rig.DelChild( "lodSettings" );
    CORE::CDataNode* fact = scene.m_rig.AddChild( "lodSettings", GUCEF_DATATYPE_OBJECT );
    *fact = settings;
    fact->SetName( "lodSettings" );

    // the bones each level removes
    UInt32 levelsWithRemovals = 0;
    CORE::CString::StringVector notes;
    scene.m_rig.DelChild( "lodBoneRemoval" );
    CORE::CDataNode* removal = scene.m_rig.AddChild( "lodBoneRemoval", GUCEF_DATATYPE_ARRAY );
    const CORE::CDataNode* group = GUCEF_NULL == groups ? GUCEF_NULL : groups->GetFirstChild();
    for ( ; GUCEF_NULL != group; group = group->GetNext() )
    {
        CORE::CString::StringVector removed;
        FindRemovedBones( *group, skeleton, removed, notes );
        CORE::CDataNode* level = removal->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_ARRAY );
        for ( size_t r=0; r<removed.size(); ++r )
            level->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_STRING )->SetValue( CORE::CVariant( removed[ r ] ) );
        if ( !removed.empty() )
            ++levelsWithRemovals;
    }
    for ( size_t n=0; n<notes.size(); ++n )
        report.AddInfo( "unreal", subject, notes[ n ] );

    // the screen sizes the mesh does not state
    UInt32 sizesTaken = 0;
    if ( rootNode < scene.m_nodes.size() && scene.m_nodes[ rootNode ].lodGroup >= 0 && (UInt32) scene.m_nodes[ rootNode ].lodGroup < scene.m_lodGroups.size() )
    {
        ASSETCONVERTER::CAssetLodGroup& lodGroup = scene.m_lodGroups[ (size_t) scene.m_nodes[ rootNode ].lodGroup ];
        const CORE::CDataNode* entry = GUCEF_NULL == groups ? GUCEF_NULL : groups->GetFirstChild();
        for ( size_t l=0; l<lodGroup.m_levels.size() && GUCEF_NULL != entry; ++l, entry = entry->GetNext() )
        {
            if ( lodGroup.m_levels[ l ].screenRelativeHeight >= 0.0f )
                continue;
            const CORE::CDataNode* size = entry->FindChild( "screenSize" );
            const Float32 value = GUCEF_NULL == size ? 0.0f : size->GetAttributeValue( "default" ).AsFloat32();
            if ( value > 0.0f )
            {
                lodGroup.m_levels[ l ].screenRelativeHeight = value;
                ++sizesTaken;
            }
        }
    }
    report.AddInfo( "unreal", subject, "LOD settings " + settings.GetAttributeValue( "name" ).AsString() + ": " + CORE::UInt32ToString( groupCount ) + " LOD groups, " + CORE::UInt32ToString( levelsWithRemovals ) + " of them remove bones, " +
                    CORE::UInt32ToString( sizesTaken ) + " screen sizes taken from the settings" );
    return groupCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealLodSettingsConverter::AddToScene( CUnrealPackage& meshPackage, UInt32 meshExport, const CUnrealPackageIndex& lodSettingsAsset, const CUnrealReferenceSkeleton& skeleton, const CUnrealObjectPathResolver& resolver, UInt32 rootNode, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( meshExport >= meshPackage.GetExports().size() || !lodSettingsAsset.IsImport() || lodSettingsAsset.ToImportIndex() >= meshPackage.GetImports().size() )
        return 0;
    const CORE::CString subject = meshPackage.GetExports()[ meshExport ].objectName;
    const CORE::CString settingsPath = meshPackage.GetImportPath( lodSettingsAsset.ToImportIndex() );
    CORE::CString settingsVfsPath;
    if ( !resolver.ResolveReference( settingsPath, ASSETCONVERTER::CAssetReference::KindDependsOn, settingsVfsPath, true ) )
    {
        report.AddInfo( "unreal", subject, "The LOD settings " + settingsPath + " are not in the pack: the LODs of the mesh keep their own screen sizes" );
        return 0;
    }
    CUnrealPackage settingsPackage;
    if ( !settingsPackage.Open( settingsVfsPath ) )
    {
        report.AddWarning( "unreal", subject, "The LOD settings package " + settingsVfsPath + " cannot be read: " + settingsPackage.GetError() );
        return 0;
    }
    const CUnrealPackage::TExportVector& exports = settingsPackage.GetExports();
    for ( size_t e=0; e<exports.size(); ++e )
    {
        if ( !exports[ e ].outerIndex.IsNull() || "SkeletalMeshLODSettings" != settingsPackage.GetClassName( exports[ e ] ) )
            continue;
        CUnrealSkeletalMeshLodSettingsReader reader;
        CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
        if ( !reader.Read( settingsPackage, (UInt32) e, settings ) )
        {
            report.AddWarning( "unreal", subject, "The LOD settings " + settingsPath + " cannot be read: " + reader.GetError() );
            return 0;
        }
        for ( size_t n=0; n<reader.GetNotes().size(); ++n )
            report.AddInfo( "unreal", subject, reader.GetNotes()[ n ] );
        return ApplyToScene( settings, skeleton, subject, rootNode, scene, report );
    }
    report.AddWarning( "unreal", subject, "The package " + settingsPath + " holds no SkeletalMeshLODSettings" );
    return 0;
}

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
