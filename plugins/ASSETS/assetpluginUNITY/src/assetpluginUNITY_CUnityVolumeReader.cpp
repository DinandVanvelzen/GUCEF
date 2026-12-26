/*
 *  reads the Volume components of a Unity scene and the volume profiles they use into the look of the scene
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
#include <algorithm>

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#include "assetpluginUNITY_CUnityReference.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYPOSTPROCESSCONVERTER_H
#include "assetpluginUNITY_CUnityPostProcessConverter.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYPOSTPROCESSCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYPOSTPROCESSCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYVOLUMEENVIRONMENTCONVERTER_H
#include "assetpluginUNITY_CUnityVolumeEnvironmentConverter.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYVOLUMEENVIRONMENTCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYVOLUMEENVIRONMENTCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYVOLUMEPARAMETERS_H
#include "assetpluginUNITY_CUnityVolumeParameters.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYVOLUMEPARAMETERS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYVOLUMEPARAMETERS_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "assetpluginUNITY_CUnityVolumeReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

using namespace ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CUnityVolumeParameters P;

/** The members that can hold the profile of a volume */
const char* const ProfileMembers[] = { "sharedProfile", "m_SharedProfile", "m_InternalProfile", "m_Profile", "profile", "m_DefaultVolumeProfile", "volumeProfile", GUCEF_NULL };

/** The components that only HDRP has: a profile that holds one is a profile of HDRP */
const char* const HdrpOnlyComponents[] = { "VisualEnvironment", "HDRISky", "GradientSky", "PhysicallyBasedSky", "HDShadowSettings", "IndirectLightingController",
                                           "CloudLayer", "VolumetricClouds", "ContactShadows", "ScreenSpaceReflection", "SubSurfaceScattering", GUCEF_NULL };

/** The name of the HDRP Global Settings asset, with the default volume profile of HDRP in its 'm_DefaultVolumeProfile' */
const char* const GlobalSettingsFileName = "HDRenderPipelineGlobalSettings.asset";

/** The extent of the look volume of a global volume with a weight below 1: it holds the camera wherever it is, in metres */
const Float32 GlobalVolumeExtent = 1.0e7f;

bool
IsHdrpOnlyComponent( const CORE::CString& name )
{
    for ( const char* const* n = HdrpOnlyComponents; GUCEF_NULL != *n; ++n )
        if ( name == *n )
            return true;
    return false;
}

/** One volume while it is converted */
class CConvertedVolume
{
    public:

    const CUnityVolumeReader::CVolumeSource* source;
    CORE::CString subject;
    bool isGlobal;
    bool isPostProcessingV2;
    Float32 priority;
    Float32 blendDistance;
    Float32 weight;
    CUnityVolumeReader::TVolumeSourceVector::size_type order;
    CAssetLookSettings look;
    CUnityVolumeEnvironmentConverter::TComponentVector environment;   /**< points into 'components' */
    GUCEF::vector< std::pair< CORE::CString, CORE::CDataNode > > components;
    CORE::CString profileName;
};

bool
LessPriority( const CConvertedVolume* a, const CConvertedVolume* b )
{
    if ( a->priority != b->priority )
        return a->priority < b->priority;
    return a->order < b->order;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnityVolumeReader::CVolumeSource::CVolumeSource( UInt32 node, const CORE::CDataNode& body, const CORE::CString& vfsPath )
    : m_node( node )
    , m_body( body )
    , m_vfsPath( vfsPath )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CUnityVolumeReader::CVolumeSource::GetNode( void ) const
{GUCEF_TRACE;

    return m_node;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode&
CUnityVolumeReader::CVolumeSource::GetBody( void ) const
{GUCEF_TRACE;

    return m_body;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnityVolumeReader::CVolumeSource::GetVfsPath( void ) const
{GUCEF_TRACE;

    return m_vfsPath;
}

/*-------------------------------------------------------------------------*/

const CORE::CString CUnityVolumeReader::VolumeScriptGuid = "172515602e62fb746b5d573b38a5fe58";
const CORE::CString CUnityVolumeReader::PostProcessVolumeScriptGuid = "8b9a305e18de0c04dbd257a21cd47087";
const Int32 CUnityVolumeReader::MonoBehaviourClassId = 114;

/*-------------------------------------------------------------------------*/

CUnityVolumeReader::CUnityVolumeReader( CUnityProject& project )
    : m_project( project )
    , m_isHdrp( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnityVolumeReader::IsHdrp( void ) const
{GUCEF_TRACE;

    return m_isHdrp;
}

/*-------------------------------------------------------------------------*/

bool
CUnityVolumeReader::IsVolume( const CORE::CDataNode& body )
{GUCEF_TRACE;

    const CUnityReference script = CUnityReference::Get( body, "m_Script" );
    if ( !script.guid.IsNULLOrEmpty() )
    {
        const CORE::CString guid = script.guid.Lowercase();
        if ( VolumeScriptGuid == guid || PostProcessVolumeScriptGuid == guid )
            return true;
    }
    const CORE::CString name = CUnityPostProcessConverter::GetComponentName( body );
    return ( "Volume" == name || "PostProcessVolume" == name ) && CUnityYamlReader::HasScalar( body, "priority" );
}

/*-------------------------------------------------------------------------*/

bool
CUnityVolumeReader::LoadProfile( const CORE::CDataNode& volume, const CORE::CString& ownPath, TProfileComponentVector& components, CORE::CString& profileName )
{GUCEF_TRACE;

    CUnityReference profile;
    for ( const char* const* member = ProfileMembers; GUCEF_NULL != *member && profile.IsNull(); ++member )
        profile = CUnityReference::Get( volume, *member );
    if ( profile.IsNull() )
        return false;
    CORE::CString path = ownPath;
    if ( !profile.IsLocal() && !m_project.ResolveGuid( profile.guid, path ) )
    {
        m_project.Warn( ownPath, "the volume profile " + profile.ToString() + " is not in the package: the volume has no settings" );
        return false;
    }
    const CUnityYamlFile* file = m_project.GetYaml( path );
    if ( GUCEF_NULL == file )
    {
        m_project.Warn( ownPath, "the volume profile " + m_project.Describe( path ) + " cannot be read: the volume has no settings" );
        return false;
    }
    if ( !profile.IsLocal() )
        m_project.AddReference( CAssetReference::KindDependsOn, path, profile.guid );

    // the profile document: the one the reference names, or else the first MonoBehaviour with a list of components
    const CUnityYamlDocument* document = 0 != profile.fileId ? file->FindDocument( profile.fileId ) : GUCEF_NULL;
    if ( GUCEF_NULL == document || ( GUCEF_NULL == document->body.FindChild( "components" ) && GUCEF_NULL == document->body.FindChild( "settings" ) ) )
    {
        document = GUCEF_NULL;
        CUnityYamlFile::TDocumentList candidates;
        file->GetDocumentsOfClass( MonoBehaviourClassId, candidates );
        for ( size_t d=0; d<candidates.size() && GUCEF_NULL == document; ++d )
            if ( GUCEF_NULL != candidates[ d ]->body.FindChild( "components" ) || GUCEF_NULL != candidates[ d ]->body.FindChild( "settings" ) )
                document = candidates[ d ];
    }
    if ( GUCEF_NULL == document )
    {
        m_project.Warn( m_project.Describe( path ), "the file holds no volume profile with a list of components" );
        return false;
    }
    profileName = CUnityYamlReader::GetString( document->body, "m_Name", ASSETCONVERTER::CVfsPaths::StemOf( path ) );
    const CORE::CDataNode* list = document->body.FindChild( "components" );
    if ( GUCEF_NULL == list )
        list = document->body.FindChild( "settings" );
    CUnityYamlReader::TNodeList items;
    CUnityYamlReader::GetItems( list, items );
    for ( size_t i=0; i<items.size(); ++i )
    {
        CUnityReference reference;
        reference.Read( items[ i ] );
        const CUnityYamlDocument* component = reference.IsNull() ? GUCEF_NULL : file->FindDocument( reference.fileId );
        if ( GUCEF_NULL == component )
        {
            m_project.Warn( m_project.Describe( path ), "a component of the volume profile " + profileName + " is not in the file: it is left out" );
            continue;
        }
        const CORE::CString name = CUnityPostProcessConverter::GetComponentName( component->body );
        if ( name.IsNULLOrEmpty() )
        {
            m_project.Warn( m_project.Describe( path ), "a component of the volume profile " + profileName + " has no class name: it is left out" );
            continue;
        }
        components.push_back( std::pair< CORE::CString, CORE::CDataNode >( name, component->body ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnityVolumeReader::ConvertComponents( const TProfileComponentVector& components, const CORE::CString& subject, const CORE::CString& profileName, CAssetLookSettings& look,
                                       CUnityVolumeEnvironmentConverter::TComponentVector& environment )
{GUCEF_TRACE;

    CORE::CString::StringSet unknown;
    CORE::CString::StringVector notes;
    for ( size_t c=0; c<components.size(); ++c )
    {
        const CORE::CString& name = components[ c ].first;
        if ( CUnityVolumeEnvironmentConverter::IsEnvironmentComponent( name ) )
            environment.push_back( CUnityVolumeEnvironmentConverter::TComponent( name, &components[ c ].second ) );
        else
        if ( !CUnityPostProcessConverter::Convert( name, components[ c ].second, look, notes ) && !CUnityPostProcessConverter::IsLookComponent( name ) )
            unknown.insert( name );
    }
    for ( size_t n=0; n<notes.size(); ++n )
        m_project.Approximate( subject, notes[ n ] );
    for ( CORE::CString::StringSet::const_iterator u = unknown.begin(); u != unknown.end(); ++u )
    {
        look.notConverted.SetAttribute( *u, 1 );
        m_project.Approximate( subject, "the component " + *u + " of the profile " + profileName + " is not converted" );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnityVolumeReader::ReadDefaultProfile( void )
{GUCEF_TRACE;

    CORE::CString::StringVector candidates;
    m_project.GetContext().FindFilesByName( GlobalSettingsFileName, candidates );
    for ( size_t c=0; c<candidates.size(); ++c )
    {
        const CUnityYamlFile* file = m_project.GetYaml( candidates[ c ] );
        const CUnityYamlDocument* settings = GUCEF_NULL == file ? GUCEF_NULL : file->FindFirstOfClass( MonoBehaviourClassId );
        if ( GUCEF_NULL == settings )
            continue;
        TProfileComponentVector components;
        CORE::CString profileName;
        if ( !LoadProfile( settings->body, candidates[ c ], components, profileName ) )
            continue;
        const CORE::CString subject = m_project.Describe( candidates[ c ] );
        CAssetScene& scene = m_project.GetScene();
        CAssetLookSettings look;
        CUnityVolumeEnvironmentConverter::TComponentVector environment;
        ConvertComponents( components, subject, profileName, look, environment );
        CUnityPostProcessConverter::MergeGroups( look, scene.m_environment.look );
        CUnityVolumeEnvironmentConverter environmentConverter( m_project );
        environmentConverter.Convert( environment, subject, scene.m_environment );
        m_project.Info( subject, "the default volume profile " + profileName + " of HDRP applies below the volumes of the scene" );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnityVolumeReader::ReadShape( const CVolumeSource& source, const CORE::CString& subject, CAssetLookVolume& volume )
{GUCEF_TRACE;

    CAssetScene& scene = m_project.GetScene();
    const CAssetNode& node = scene.m_nodes[ source.GetNode() ];
    const CAssetCollider* shape = GUCEF_NULL;
    UInt32 others = 0;
    for ( size_t c=0; c<node.colliders.size(); ++c )
    {
        const CAssetCollider& collider = node.colliders[ c ];
        if ( GUCEF_NULL == shape && ( COLLIDERSHAPE_BOX == collider.shape || COLLIDERSHAPE_SPHERE == collider.shape ) )
            shape = &collider;
        else
            ++others;
    }
    if ( GUCEF_NULL == shape )
    {
        if ( node.colliders.empty() )
        {
            m_project.Warn( subject, "the local volume has no collider: Unity gives such a volume no influence, it is left out" );
            return false;
        }
        // any collider gives a local volume its extent in Unity; the look volume of the model has the shapes box and sphere
        CORE::CString::StringSet kinds;
        for ( size_t c=0; c<node.colliders.size(); ++c )
        {
            static const char* const names[ COLLIDERSHAPE_COUNT ] = { "box", "sphere", "capsule", "cylinder", "convex mesh", "mesh" };
            const UInt32 index = (UInt32) node.colliders[ c ].shape;
            kinds.insert( index < (UInt32) COLLIDERSHAPE_COUNT ? names[ index ] : "unknown" );
        }
        CORE::CString what;
        for ( CORE::CString::StringSet::const_iterator k = kinds.begin(); k != kinds.end(); ++k )
            what += ( what.IsNULLOrEmpty() ? "" : ", " ) + *k;
        m_project.Skip( subject, "the local volume has a " + what + " collider as its extent: the look volume of the model has the shapes box and sphere only, the volume is left out" );
        return false;
    }
    if ( others > 0 )
        m_project.Approximate( subject, CORE::UInt32ToString( others ) + " further collider(s) of the volume are not part of its shape: only the first box or sphere is" );

    // the lossy scale of the node: the volume of the look has no scale of its own
    Float32 scale[ 3 ] = { 1.0f, 1.0f, 1.0f };
    for ( Int32 n = (Int32) source.GetNode(); n >= 0; n = scene.m_nodes[ n ].parent )
    {
        scale[ 0 ] *= fabsf( scene.m_nodes[ n ].transform.scale.x );
        scale[ 1 ] *= fabsf( scene.m_nodes[ n ].transform.scale.y );
        scale[ 2 ] *= fabsf( scene.m_nodes[ n ].transform.scale.z );
    }
    if ( COLLIDERSHAPE_BOX == shape->shape )
    {
        volume.shape = CAssetLookVolume::SHAPE_BOX;
        for ( UInt32 a=0; a<3; ++a )
            volume.extents[ a ] = 2.0f * shape->halfExtents[ a ] * scale[ a ];
    }
    else
    {
        const Float32 largest = std::max( scale[ 0 ], std::max( scale[ 1 ], scale[ 2 ] ) );
        volume.shape = CAssetLookVolume::SHAPE_SPHERE;
        volume.extents[ 0 ] = volume.extents[ 1 ] = volume.extents[ 2 ] = 2.0f * shape->radius * largest;
    }

    // a collider with a centre: the volume sits on a child node at the centre
    const Float32 x = shape->transform.position.x;
    const Float32 y = shape->transform.position.y;
    const Float32 z = shape->transform.position.z;
    volume.node = (Int32) source.GetNode();
    if ( fabsf( x ) > 1e-6f || fabsf( y ) > 1e-6f || fabsf( z ) > 1e-6f )
    {
        const UInt32 child = scene.AddNode( node.name + ".volume", (Int32) source.GetNode() );
        scene.m_nodes[ child ].transform.position = MATH::TFloat32Transform3D::TPositionVector( x, y, z );
        volume.node = (Int32) child;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnityVolumeReader::ReadVolumes( const TVolumeSourceVector& volumes, const GUCEF::set< Int64 >& inactive, bool isHdrp )
{GUCEF_TRACE;

    CAssetScene& scene = m_project.GetScene();
    GUCEF::vector< CConvertedVolume* > converted;
    GUCEF::vector< CConvertedVolume* > owned;
    bool hdrp = isHdrp;
    for ( TVolumeSourceVector::size_type v=0; v<volumes.size(); ++v )
    {
        const CVolumeSource& source = volumes[ v ];
        const CORE::CString subject = scene.m_nodes[ source.GetNode() ].name + ".Volume";
        if ( inactive.find( (Int64) source.GetNode() ) != inactive.end() )
        {
            m_project.Info( subject, "the volume is on an object that is not active in Unity: it is left out" );
            continue;
        }
        if ( !CUnityYamlReader::GetBool( source.GetBody(), "m_Enabled", true ) )
        {
            m_project.Info( subject, "the volume component is disabled in Unity: it is left out" );
            continue;
        }
        CConvertedVolume* item = new CConvertedVolume;
        owned.push_back( item );
        item->source = &source;
        item->subject = subject;
        item->order = v;
        item->isGlobal = CUnityYamlReader::HasScalar( source.GetBody(), "m_IsGlobal" ) ? CUnityYamlReader::GetBool( source.GetBody(), "m_IsGlobal", true ) : CUnityYamlReader::GetBool( source.GetBody(), "isGlobal", true );
        const CUnityReference script = CUnityReference::Get( source.GetBody(), "m_Script" );
        item->isPostProcessingV2 = script.guid.Lowercase() == PostProcessVolumeScriptGuid || CUnityPostProcessConverter::PIPELINE_POSTPROCESSING_V2 == CUnityPostProcessConverter::GetPipeline( source.GetBody() ) ||
                                   "PostProcessVolume" == CUnityPostProcessConverter::GetComponentName( source.GetBody() );
        item->priority = CUnityYamlReader::GetFloat( source.GetBody(), "priority", 0.0f );
        item->blendDistance = CUnityYamlReader::GetFloat( source.GetBody(), "blendDistance", 0.0f );
        item->weight = CUnityYamlReader::GetFloat( source.GetBody(), "weight", 1.0f );
        if ( item->weight <= 0.0f )
        {
            m_project.Info( subject, "the volume has the weight 0: it has no effect and is left out" );
            continue;
        }
        if ( !LoadProfile( source.GetBody(), source.GetVfsPath(), item->components, item->profileName ) )
        {
            m_project.Warn( subject, "the volume has no readable profile: it is left out" );
            continue;
        }
        for ( size_t c=0; c<item->components.size() && !hdrp; ++c )
            hdrp = IsHdrpOnlyComponent( item->components[ c ].first ) || CUnityPostProcessConverter::PIPELINE_HDRP == CUnityPostProcessConverter::GetPipeline( item->components[ c ].second );
        ConvertComponents( item->components, subject, item->profileName, item->look, item->environment );
        converted.push_back( item );
    }
    m_isHdrp = hdrp;

    // HDRP: the default volume profile applies below every volume
    if ( hdrp && !ReadDefaultProfile() )
        m_project.Info( "Volume", "the package has no HDRP Global Settings asset with a default volume profile: the defaults of HDRP apply below the volumes" );

    // the global volumes in the order of priority: what a higher one overrides replaces the lower one
    GUCEF::vector< CConvertedVolume* > globals;
    for ( size_t i=0; i<converted.size(); ++i )
        if ( converted[ i ]->isGlobal )
            globals.push_back( converted[ i ] );
    std::stable_sort( globals.begin(), globals.end(), LessPriority );
    CUnityVolumeEnvironmentConverter environmentConverter( m_project );
    bool blended = false;
    for ( size_t g=0; g<globals.size(); ++g )
    {
        CConvertedVolume& item = *globals[ g ];
        if ( item.weight >= 1.0f && !blended )
        {
            CUnityPostProcessConverter::MergeGroups( item.look, scene.m_environment.look );
            m_project.Info( item.subject, "the global volume with the profile " + item.profileName + " and the priority " + CORE::FloatToString( item.priority ) + " sets the look of the scene" );
        }
        else
        {
            // a weight below 1 blends the volume with the ones below it, the runtime does that for a look volume; the global volumes above it follow, which keeps the order
            blended = true;
            if ( 0 != item.look.overrides )
            {
                CAssetLookVolume volume;
                volume.node = (Int32) item.source->GetNode();
                volume.shape = CAssetLookVolume::SHAPE_BOX;
                volume.extents[ 0 ] = volume.extents[ 1 ] = volume.extents[ 2 ] = GlobalVolumeExtent;
                volume.blendDistance = 0.0f;
                volume.priority = item.priority;
                volume.weight = item.weight > 1.0f ? 1.0f : item.weight;
                volume.falloff = item.isPostProcessingV2 ? CAssetLookVolume::FALLOFF_QUADRATIC_HALVED_DISTANCE : CAssetLookVolume::FALLOFF_QUADRATIC;
                volume.settings = item.look;
                scene.m_lookVolumes.push_back( volume );
            }
            if ( item.weight < 1.0f )
                m_project.Approximate( item.subject, "the weight " + CORE::FloatToString( item.weight ) + " of a global volume blends it with the volumes below it: its look is a look volume of " + CORE::FloatToString( GlobalVolumeExtent ) +
                                       " m with that weight; the fog, sky and clouds of the volume are applied in full" );
            else
                m_project.Info( item.subject, "the global volume with the profile " + item.profileName + " has a higher priority than a volume with a weight below 1: it is a look volume of " + CORE::FloatToString( GlobalVolumeExtent ) + " m, which keeps the order" );
        }
        environmentConverter.Convert( item.environment, item.subject, scene.m_environment );
    }

    // HDRP without an exposure override anywhere: its default is a fixed exposure of EV100 0
    if ( hdrp && 0 == ( scene.m_environment.look.overrides & CAssetLookSettings::OVERRIDE_EXPOSURE ) )
    {
        scene.m_environment.look.overrides |= CAssetLookSettings::OVERRIDE_EXPOSURE;
        scene.m_environment.look.exposureMode = CAssetLookSettings::EXPOSUREMODE_FIXED;
        scene.m_environment.look.exposureEv100 = 0.0f;
        m_project.Info( "Volume", "no volume of the HDRP scene overrides the exposure: the default of HDRP, a fixed EV100 of 0, applies" );
    }

    // the local volumes
    UInt32 count = (UInt32) globals.size();
    for ( size_t i=0; i<converted.size(); ++i )
    {
        CConvertedVolume& item = *converted[ i ];
        if ( item.isGlobal )
            continue;
        if ( !item.environment.empty() )
        {
            CORE::CString names;
            for ( size_t e=0; e<item.environment.size(); ++e )
                names += ( names.IsNULLOrEmpty() ? "" : ", " ) + item.environment[ e ].first;
            m_project.Approximate( item.subject, "a local volume cannot override the fog, the sky or the clouds in the look volume: " + names + " of the profile " + item.profileName + " are left out" );
        }
        CAssetLookVolume volume;
        if ( !ReadShape( *item.source, item.subject, volume ) )
            continue;
        volume.blendDistance = item.blendDistance;
        volume.priority = item.priority;
        volume.weight = item.weight > 1.0f ? 1.0f : item.weight;
        volume.falloff = item.isPostProcessingV2 ? CAssetLookVolume::FALLOFF_QUADRATIC_HALVED_DISTANCE : CAssetLookVolume::FALLOFF_QUADRATIC;
        volume.settings = item.look;
        scene.m_lookVolumes.push_back( volume );
        ++count;
        m_project.Info( item.subject, "the local volume with the profile " + item.profileName + " becomes a look volume of " + CORE::FloatToString( volume.extents[ 0 ] ) + " x " +
                        CORE::FloatToString( volume.extents[ 1 ] ) + " x " + CORE::FloatToString( volume.extents[ 2 ] ) + " m with the blend distance " + CORE::FloatToString( volume.blendDistance ) );
    }
    for ( size_t i=0; i<owned.size(); ++i )
        delete owned[ i ];
    return count;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
