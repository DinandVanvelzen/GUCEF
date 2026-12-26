/*
 *  assetpluginUNREAL: Puts the translation retargeting modes and the retarget sources of a Skeleton asset in the rig facts of a scene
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONRIGFACTS_H
#include "assetpluginUNREAL_CUnrealSkeletonRigFacts.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONRIGFACTS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONRIGFACTS_H ? */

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

void
AddNumbers( CORE::CDataNode& entry, const char* name, const Float64* values, UInt32 count )
{GUCEF_TRACE;

    CORE::CDataNode* list = entry.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( UInt32 i=0; i<count; ++i )
        list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( (Float32) values[ i ] ) );
}

}

/*-------------------------------------------------------------------------*/

bool
CUnrealSkeletonRigFacts::HasRetargetSource( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& name )
{GUCEF_TRACE;

    const CORE::CDataNode* container = scene.m_rig.FindChild( "retargetSources" );
    return GUCEF_NULL != container && GUCEF_NULL != container->FindChild( name );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSkeletonRigFacts::AddRetargetSource( const CORE::CString& name, const GUCEF::vector< Float64 >& pose, const CUnrealReferenceSkeleton& skeleton, ASSETCONVERTER::CAssetScene& scene )
{GUCEF_TRACE;

    const CUnrealReferenceSkeleton::TBoneVector& bones = skeleton.GetBones();
    if ( name.IsNULLOrEmpty() || pose.size() != bones.size() * 10 || HasRetargetSource( scene, name ) )
        return false;

    // the pose per bone in file order is rotation, translation, scale
    CORE::CDataNode* container = scene.m_rig.FindOrAddChild( "retargetSources", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* list = container->AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( size_t b=0; b<bones.size(); ++b )
    {
        const Float64* t = &pose[ b * 10 ];
        CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "bone", bones[ b ].name );
        AddNumbers( *entry, "translation", t + 4, 3 );
        AddNumbers( *entry, "rotation", t, 4 );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealSkeletonRigFacts::AddToScene( const CUnrealSkeletonReader& reader, const CUnrealReferenceSkeleton& skeleton, const CORE::CString& subject, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    const CUnrealReferenceSkeleton::TBoneVector& bones = skeleton.GetBones();
    UInt32 written = 0;

    // the modes
    const CORE::CString::StringVector& modes = reader.GetTranslationModes();
    UInt32 modeCount = 0;
    for ( size_t b=0; b<bones.size() && b<modes.size(); ++b )
    {
        if ( modes[ b ].IsNULLOrEmpty() )
            continue;
        scene.m_rig.FindOrAddChild( "translationRetarget", GUCEF_DATATYPE_OBJECT )->SetAttribute( bones[ b ].name, modes[ b ] );
        ++modeCount;
    }
    written += modeCount;

    // the retarget sources
    UInt32 sourceCount = 0;
    const CUnrealSkeletonReader::TRetargetSourceVector& sources = reader.GetRetargetSources();
    for ( size_t s=0; s<sources.size(); ++s )
        if ( AddRetargetSource( sources[ s ].name, sources[ s ].pose, skeleton, scene ) )
            ++sourceCount;
    written += sourceCount;

    for ( size_t n=0; n<reader.GetNotes().size(); ++n )
        report.AddInfo( "unreal", subject, reader.GetNotes()[ n ] );
    if ( modeCount > 0 || sourceCount > 0 )
        report.AddInfo( "unreal", subject, "Skeleton retargeting: " + CORE::UInt32ToString( modeCount ) + " bones with a translation retargeting mode other than animation, " + CORE::UInt32ToString( sourceCount ) + " retarget sources" );
    return written;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealSkeletonRigFacts::AddOfMesh( CUnrealPackage& meshPackage, UInt32 meshExport, const CUnrealPackageIndex& skeletonAsset, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( meshExport >= meshPackage.GetExports().size() || !skeletonAsset.IsImport() || skeletonAsset.ToImportIndex() >= meshPackage.GetImports().size() )
        return 0;
    const CORE::CString subject = meshPackage.GetExports()[ meshExport ].objectName;
    const CORE::CString skeletonPath = meshPackage.GetImportPath( skeletonAsset.ToImportIndex() );
    CORE::CString skeletonVfsPath;
    if ( !resolver.ResolveReference( skeletonPath, ASSETCONVERTER::CAssetReference::KindDependsOn, skeletonVfsPath, true ) )
        return 0;
    CUnrealPackage skeletonPackage;
    if ( !skeletonPackage.Open( skeletonVfsPath ) )
    {
        report.AddInfo( "unreal", subject, "The skeleton package " + skeletonVfsPath + " cannot be read: " + skeletonPackage.GetError() );
        return 0;
    }
    const CUnrealPackage::TExportVector& exports = skeletonPackage.GetExports();
    for ( size_t e=0; e<exports.size(); ++e )
    {
        if ( !exports[ e ].outerIndex.IsNull() || "Skeleton" != skeletonPackage.GetClassName( exports[ e ] ) )
            continue;
        CUnrealSkeletonReader reader;
        CUnrealReferenceSkeleton skeleton;
        if ( !reader.Read( skeletonPackage, (UInt32) e, skeleton ) )
        {
            report.AddInfo( "unreal", subject, "The skeleton " + skeletonPath + " cannot be read: " + reader.GetError() );
            return 0;
        }
        return AddToScene( reader, skeleton, subject, scene, report );
    }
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
