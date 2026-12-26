/*
 *  assetpluginUNREAL: SubsurfaceProfile assets as subsurface profiles of the intermediate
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H
#include "assetpluginUNREAL_CUnrealArchiveReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#include "assetpluginUNREAL_CUnrealSubsurfaceProfileConverter.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const ProfileClass = "SubsurfaceProfile";

const char* const CUnrealSubsurfaceProfileConverter::DefaultsSettingName = "subsurfaceProfileDefaults";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The field of the settings struct of the asset, else of the defaults; null when neither has it */
const CORE::CDataNode*
FindField( const CORE::CDataNode& settings, const CORE::CDataNode* defaults, const char* name )
{GUCEF_TRACE;

    const CORE::CDataNode* node = settings.FindChild( name );
    if ( GUCEF_NULL == node && GUCEF_NULL != defaults )
        node = defaults->FindChild( name );
    return node;
}

/** A component of a colour: the attribute of the binary struct, else the child of a settings entry */
Float32
Component( const CORE::CDataNode& colour, const char* component )
{GUCEF_TRACE;

    const CORE::CDataNode* child = colour.FindChild( component );
    if ( GUCEF_NULL != child )
        return child->GetValue().AsFloat32( 0.0f, true );
    return colour.GetAttributeValue( component ).AsFloat32( 0.0f, true );
}

bool
ReadColour( const CORE::CDataNode& settings, const CORE::CDataNode* defaults, const char* name, Float32 rgb[ 3 ], CORE::CString& lacking )
{GUCEF_TRACE;

    const CORE::CDataNode* node = FindField( settings, defaults, name );
    if ( GUCEF_NULL == node )
    {
        lacking += ( lacking.IsNULLOrEmpty() ? "" : ", " ) + CORE::CString( name );
        return false;
    }
    rgb[ 0 ] = Component( *node, "r" );
    rgb[ 1 ] = Component( *node, "g" );
    rgb[ 2 ] = Component( *node, "b" );
    return true;
}

bool
ReadFloat( const CORE::CDataNode& settings, const CORE::CDataNode* defaults, const char* name, Float32& value, CORE::CString& lacking )
{GUCEF_TRACE;

    const CORE::CDataNode* node = FindField( settings, defaults, name );
    if ( GUCEF_NULL == node )
    {
        lacking += ( lacking.IsNULLOrEmpty() ? "" : ", " ) + CORE::CString( name );
        return false;
    }
    value = node->GetValue().AsFloat32( 0.0f, true );
    return true;
}

bool
ReadBool( const CORE::CDataNode& settings, const CORE::CDataNode* defaults, const char* name, bool& value, CORE::CString& lacking )
{GUCEF_TRACE;

    const CORE::CDataNode* node = FindField( settings, defaults, name );
    if ( GUCEF_NULL == node )
    {
        lacking += ( lacking.IsNULLOrEmpty() ? "" : ", " ) + CORE::CString( name );
        return false;
    }
    value = node->GetValue().AsBool( false );
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CUnrealSubsurfaceProfileConverter::Convert( const CORE::CDataNode& settings                        ,
                                            const CORE::CDataNode* defaults                        ,
                                            ASSETCONVERTER::CAssetSubsurfaceProfile& profile       ,
                                            CORE::CString& problem                                 )
{GUCEF_TRACE;

    const CORE::CString name = profile.name;
    profile = ASSETCONVERTER::CAssetSubsurfaceProfile();
    profile.name = name;
    profile.source = "unreal";

    // the parametrisation first: what the asset says decides which fields matter
    CORE::CString lacking;
    bool burley = false;
    bool meanFreePath = false;
    Float32 worldUnitScale = 1.0f;
    const bool hasBurley = ReadBool( settings, defaults, "bEnableBurley", burley, lacking );
    if ( hasBurley && !burley )
    {
        problem = "the profile is the separable one (bEnableBurley is off: ScatterRadius, SubsurfaceColor and FalloffColor): the profile of the runtime is the Burley normalized diffusion profile only";
        return false;
    }
    const bool hasMeanFreePath = ReadBool( settings, defaults, "bEnableMeanFreePath", meanFreePath, lacking );
    if ( hasMeanFreePath && !meanFreePath )
    {
        problem = "the profile uses the diffuse mean free path (bEnableMeanFreePath is off): how it relates to the mean free path of the profile of the runtime is not stated by Epic";
        return false;
    }
    const bool hasUnitScale = ReadFloat( settings, defaults, "WorldUnitScale", worldUnitScale, lacking );
    if ( hasUnitScale && worldUnitScale != 1.0f )
    {
        problem = "WorldUnitScale is " + CORE::FloatToString( worldUnitScale ) + ": how it combines with MeanFreePathDistance is not stated by Epic (only the value 1 leaves the mean free path in centimetres as MeanFreePathDistance times MeanFreePathColor)";
        return false;
    }

    Float32 albedo[ 3 ] = { 1.0f, 1.0f, 1.0f };
    Float32 colour[ 3 ] = { 1.0f, 1.0f, 1.0f };
    Float32 distance = 0.0f;
    ReadColour( settings, defaults, "SurfaceAlbedo", albedo, lacking );
    ReadColour( settings, defaults, "MeanFreePathColor", colour, lacking );
    ReadFloat( settings, defaults, "MeanFreePathDistance", distance, lacking );
    ReadColour( settings, defaults, "Tint", profile.tint, lacking );
    ReadColour( settings, defaults, "BoundaryColorBleed", profile.boundaryColorBleed, lacking );
    ReadColour( settings, defaults, "TransmissionTintColor", profile.transmissionTint, lacking );
    ReadFloat( settings, defaults, "ExtinctionScale", profile.extinctionScale, lacking );
    ReadFloat( settings, defaults, "NormalScale", profile.normalScale, lacking );
    ReadFloat( settings, defaults, "ScatteringDistribution", profile.scatteringDistribution, lacking );
    ReadFloat( settings, defaults, "IOR", profile.ior, lacking );
    ReadFloat( settings, defaults, "Roughness0", profile.roughness0, lacking );
    ReadFloat( settings, defaults, "Roughness1", profile.roughness1, lacking );
    ReadFloat( settings, defaults, "LobeMix", profile.lobeMix, lacking );
    if ( !lacking.IsNULLOrEmpty() )
    {
        problem = "the fields " + lacking + " are not stored in the asset (it stores only what differs from the defaults of the engine, which Epic does not state) and the settings entry " +
                  CORE::CString( DefaultsSettingName ) + " does not give them";
        return false;
    }

    for ( UInt32 c=0; c<3; ++c )
    {
        profile.surfaceAlbedo[ c ] = albedo[ c ];
        profile.meanFreePath[ c ] = colour[ c ] * distance / 100.0f;     // centimetres to metres
    }
    profile.model = "burley";
    profile.transmissionMode = "regular";
    return profile.IsValid( problem );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSubsurfaceProfileConverter::Read( CUnrealPackage& package                                   ,
                                         UInt32 exportIndex                                        ,
                                         const CORE::CDataNode* defaults                           ,
                                         ASSETCONVERTER::CAssetSubsurfaceProfile& profile          ,
                                         CORE::CString& problem                                    )
{GUCEF_TRACE;

    profile = ASSETCONVERTER::CAssetSubsurfaceProfile();
    if ( exportIndex >= package.GetExports().size() || ProfileClass != package.GetClassName( package.GetExports()[ exportIndex ] ) )
    {
        problem = "the export is not a SubsurfaceProfile";
        return false;
    }
    CUnrealArchiveReader reader;
    CORE::CDataNode root( "root" );
    CUnrealPropertyReader properties( package );
    if ( !package.OpenExportRange( exportIndex, reader ) || !properties.ReadExport( reader, root, ProfileClass ) )
    {
        problem = "the properties of the SubsurfaceProfile cannot be read";
        return false;
    }
    profile.name = package.GetExportPath( exportIndex );

    // an asset that stores nothing at all differs from the defaults in nothing: its struct is not in the tree
    const CORE::CDataNode* settings = root.FindChild( "Settings" );
    CORE::CDataNode empty( "Settings" );
    return Convert( GUCEF_NULL != settings ? *settings : empty, defaults, profile, problem );
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealSubsurfaceProfileConverter::FindProfile( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& objectPath )
{GUCEF_TRACE;

    for ( size_t p=0; p<scene.m_subsurfaceProfiles.size(); ++p )
        if ( scene.m_subsurfaceProfiles[ p ].name == objectPath )
            return (Int32) p;
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealSubsurfaceProfileConverter::AddToScene( CUnrealPackage& package                     ,
                                               UInt32 exportIndex                          ,
                                               ASSETCONVERTER::CAssetScene& scene          ,
                                               ASSETCONVERTER::CConversionReport& report   )
{GUCEF_TRACE;

    if ( exportIndex >= package.GetExports().size() )
        return -1;
    const CORE::CString objectPath = package.GetExportPath( exportIndex );
    const Int32 known = FindProfile( scene, objectPath );
    if ( known >= 0 )
        return known;

    ASSETCONVERTER::CAssetSubsurfaceProfile profile;
    CORE::CString problem;
    if ( !Read( package, exportIndex, scene.m_settings.FindChild( DefaultsSettingName ), profile, problem ) )
    {
        report.AddSkipped( "unreal", objectPath, "Class SubsurfaceProfile: not converted: " + problem );
        return -1;
    }
    scene.m_subsurfaceProfiles.push_back( profile );
    report.AddInfo( "unreal", objectPath, "Subsurface profile: Burley, mean free path (" + CORE::FloatToString( profile.meanFreePath[ 0 ] * 100.0f ) + ", " +
                    CORE::FloatToString( profile.meanFreePath[ 1 ] * 100.0f ) + ", " + CORE::FloatToString( profile.meanFreePath[ 2 ] * 100.0f ) + ") cm" );
    return (Int32) scene.m_subsurfaceProfiles.size() - 1;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealSubsurfaceProfileConverter::AddProfileOfPath( const CORE::CString& objectPath               ,
                                                     const CUnrealObjectPathResolver& resolver     ,
                                                     ASSETCONVERTER::CAssetScene& scene            ,
                                                     CORE::CString& problem                        )
{GUCEF_TRACE;

    if ( objectPath.IsNULLOrEmpty() )
    {
        problem = "the material names no subsurface profile";
        return -1;
    }
    const Int32 known = FindProfile( scene, objectPath );
    if ( known >= 0 )
        return known;
    CORE::CString vfsPath;
    if ( !resolver.ResolveReference( objectPath, ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, true ) )
    {
        problem = "the subsurface profile " + objectPath + " is not in the pack";
        return -1;
    }
    CUnrealPackage package;
    if ( !package.Open( vfsPath ) )
    {
        problem = "the package of the subsurface profile " + objectPath + " cannot be read: " + package.GetError();
        return -1;
    }
    for ( size_t e=0; e<package.GetExports().size(); ++e )
    {
        if ( !package.GetExports()[ e ].outerIndex.IsNull() || ProfileClass != package.GetClassName( package.GetExports()[ e ] ) || package.GetExportPath( (UInt32) e ) != objectPath )
            continue;
        ASSETCONVERTER::CAssetSubsurfaceProfile profile;
        if ( !Read( package, (UInt32) e, scene.m_settings.FindChild( DefaultsSettingName ), profile, problem ) )
        {
            problem = "the subsurface profile " + objectPath + ": " + problem;
            return -1;
        }
        scene.m_subsurfaceProfiles.push_back( profile );
        return (Int32) scene.m_subsurfaceProfiles.size() - 1;
    }
    problem = "the package holds no SubsurfaceProfile of the object path " + objectPath;
    return -1;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
