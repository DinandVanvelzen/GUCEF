/*
 *  OgrePlugin_GucefParticleFX: GUCEF particle affectors and renderers for Ogre's ParticleFX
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
//      INCLUDES                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <algorithm>
#include <sstream>

#include "Ogre.h"
#include "OgreParticle.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H
#include "OgrePlugin_GucefParticleFX_CTParameter.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H ? */

#include "OgrePlugin_GucefParticleFX_CMeshParticleRenderer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CTParameter< CMeshParticleRenderer > TParameter;

/** Reads up to 'count' numbers from the start of 'text'; returns how many were read */
size_t
ReadNumbers( const Ogre::String& text, float* values, size_t count )
{
    std::istringstream in( text );
    size_t n = 0;
    while ( n < count && ( in >> values[ n ] ) )
        ++n;
    return n;
}

bool
ParseVector3( const Ogre::String& text, Ogre::Vector3& out )
{
    float v[ 3 ];
    if ( 3 != ReadNumbers( text, v, 3 ) )
        return false;
    out = Ogre::Vector3( v[ 0 ], v[ 1 ], v[ 2 ] );
    return true;
}

Ogre::String
ToText( const Ogre::Vector3& v )
{
    return Ogre::StringConverter::toString( v );
}

bool
ParseBool( const Ogre::String& text )
{
    return "true" == text || "on" == text || "yes" == text || "1" == text;
}

const char* const FacingNames[] = { "default", "velocity", "camera_position", "camera_plane" };
const char* const OrderNames[] = { "xyz", "xzy", "yxz", "yzx", "zxy", "zyx" };
const char* const SortNames[] = { "none", "view_depth", "age_ascending", "age_descending" };

template< class E >
bool
ParseName( const Ogre::String& text, const char* const* names, unsigned int count, E& out )
{
    for ( unsigned int i=0; i<count; ++i )
        if ( text == names[ i ] )
        {
            out = (E) i;
            return true;
        }
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucef_mesh: the value \"" << text << "\" is not known and is ignored" );
    return false;
}

// the parameter commands: one per script parameter
Ogre::String GetReferenceSize( const CMeshParticleRenderer& r ) { return Ogre::StringConverter::toString( r.GetSettings().referenceSize ); }
void SetReferenceSize( CMeshParticleRenderer& r, const Ogre::String& v ) { r.GetSettings().referenceSize = Ogre::StringConverter::parseReal( v, 1.0f ); }
Ogre::String GetMesh( const CMeshParticleRenderer& r ) { return r.GetSettings().entries.empty() ? Ogre::String() : r.GetSettings().entries[ 0 ].mesh; }
void SetMesh( CMeshParticleRenderer& r, const Ogre::String& v ) { if ( !r.AddMeshEntry( v ) ) GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucef_mesh: the mesh entry \"" << v << "\" does not parse" ); }
Ogre::String GetMaterialOverride( const CMeshParticleRenderer& r ) { return r.GetSettings().overrideMaterials.empty() ? Ogre::String() : r.GetSettings().overrideMaterials[ 0 ]; }
void SetMaterialOverride( CMeshParticleRenderer& r, const Ogre::String& v ) { r.GetSettings().overrideMaterials.assign( 1, v ); }
Ogre::String GetMaterialPerSubmesh( const CMeshParticleRenderer& r )
{
    Ogre::String text;
    for ( size_t i=0; i<r.GetSettings().overrideMaterials.size(); ++i )
        text += ( 0 == i ? "" : " " ) + r.GetSettings().overrideMaterials[ i ];
    return text;
}
void SetMaterialPerSubmesh( CMeshParticleRenderer& r, const Ogre::String& v )
{
    r.GetSettings().overrideMaterials.clear();
    std::istringstream in( v );
    Ogre::String name;
    while ( in >> name )
        r.GetSettings().overrideMaterials.push_back( "-" == name ? Ogre::String() : name );
}
Ogre::String GetFacing( const CMeshParticleRenderer& r ) { return FacingNames[ r.GetSettings().facing ]; }
void SetFacing( CMeshParticleRenderer& r, const Ogre::String& v ) { ParseName( v, FacingNames, 4, r.GetSettings().facing ); }
Ogre::String GetFacingAxis( const CMeshParticleRenderer& r ) { return ToText( r.GetSettings().facingAxis ); }
void SetFacingAxis( CMeshParticleRenderer& r, const Ogre::String& v ) { ParseVector3( v, r.GetSettings().facingAxis ); }
Ogre::String GetUpAxis( const CMeshParticleRenderer& r ) { return ToText( r.GetSettings().upAxis ); }
void SetUpAxis( CMeshParticleRenderer& r, const Ogre::String& v ) { ParseVector3( v, r.GetSettings().upAxis ); }
Ogre::String GetLockedAxis( const CMeshParticleRenderer& r ) { return r.GetSettings().lockedAxisEnabled ? ToText( r.GetSettings().lockedAxis ) + ( r.GetSettings().lockedAxisWorld ? " world" : " local" ) : Ogre::String(); }
void SetLockedAxis( CMeshParticleRenderer& r, const Ogre::String& v )
{
    std::istringstream in( v );
    float values[ 3 ] = { 0.0f, 0.0f, 0.0f };
    Ogre::String space = "local";
    if ( !( in >> values[ 0 ] >> values[ 1 ] >> values[ 2 ] ) )
        return;
    in >> space;
    r.GetSettings().lockedAxis = Ogre::Vector3( values[ 0 ], values[ 1 ], values[ 2 ] );
    r.GetSettings().lockedAxisWorld = ( "world" == space );
    r.GetSettings().lockedAxisEnabled = r.GetSettings().lockedAxis.squaredLength() > 0.0f;
}
Ogre::String GetScaleMin( const CMeshParticleRenderer& r ) { return ToText( r.GetSettings().scaleMin ); }
void SetScaleMin( CMeshParticleRenderer& r, const Ogre::String& v ) { ParseVector3( v, r.GetSettings().scaleMin ); }
Ogre::String GetScaleMax( const CMeshParticleRenderer& r ) { return ToText( r.GetSettings().scaleMax ); }
void SetScaleMax( CMeshParticleRenderer& r, const Ogre::String& v ) { ParseVector3( v, r.GetSettings().scaleMax ); }
Ogre::String GetScaleUniform( const CMeshParticleRenderer& r ) { return r.GetSettings().scaleUniform ? "true" : "false"; }
void SetScaleUniform( CMeshParticleRenderer& r, const Ogre::String& v ) { r.GetSettings().scaleUniform = ParseBool( v ); }
Ogre::String GetStartRotationMin( const CMeshParticleRenderer& r ) { return ToText( r.GetSettings().startRotationMin ); }
void SetStartRotationMin( CMeshParticleRenderer& r, const Ogre::String& v ) { ParseVector3( v, r.GetSettings().startRotationMin ); }
Ogre::String GetStartRotationMax( const CMeshParticleRenderer& r ) { return ToText( r.GetSettings().startRotationMax ); }
void SetStartRotationMax( CMeshParticleRenderer& r, const Ogre::String& v ) { ParseVector3( v, r.GetSettings().startRotationMax ); }
Ogre::String GetRotationRateMin( const CMeshParticleRenderer& r ) { return ToText( r.GetSettings().rotationRateMin ); }
void SetRotationRateMin( CMeshParticleRenderer& r, const Ogre::String& v ) { ParseVector3( v, r.GetSettings().rotationRateMin ); }
Ogre::String GetRotationRateMax( const CMeshParticleRenderer& r ) { return ToText( r.GetSettings().rotationRateMax ); }
void SetRotationRateMax( CMeshParticleRenderer& r, const Ogre::String& v ) { ParseVector3( v, r.GetSettings().rotationRateMax ); }
Ogre::String GetRotationOrder( const CMeshParticleRenderer& r ) { return OrderNames[ r.GetSettings().rotationOrder ]; }
void SetRotationOrder( CMeshParticleRenderer& r, const Ogre::String& v ) { ParseName( v, OrderNames, 6, r.GetSettings().rotationOrder ); }
Ogre::String GetSubUv( const CMeshParticleRenderer& r )
{
    return Ogre::StringConverter::toString( r.GetSettings().subUvColumns ) + " " + Ogre::StringConverter::toString( r.GetSettings().subUvRows ) + ( r.GetSettings().subUvBlend ? " blend" : "" );
}
void SetSubUv( CMeshParticleRenderer& r, const Ogre::String& v )
{
    std::istringstream in( v );
    unsigned int columns = 1, rows = 1;
    Ogre::String blend;
    if ( !( in >> columns >> rows ) || 0 == columns || 0 == rows )
        return;
    in >> blend;
    r.GetSettings().subUvColumns = columns;
    r.GetSettings().subUvRows = rows;
    r.GetSettings().subUvBlend = ( "blend" == blend );
}
Ogre::String GetSubUvFrames( const CMeshParticleRenderer& r ) { return Ogre::StringConverter::toString( r.GetSettings().subUvFramesPerLife ); }
void SetSubUvFrames( CMeshParticleRenderer& r, const Ogre::String& v ) { r.GetSettings().subUvFramesPerLife = Ogre::StringConverter::parseReal( v, 0.0f ); }
Ogre::String GetSubUvStart( const CMeshParticleRenderer& r ) { return Ogre::StringConverter::toString( r.GetSettings().subUvStart ); }
void SetSubUvStart( CMeshParticleRenderer& r, const Ogre::String& v ) { r.GetSettings().subUvStart = Ogre::StringConverter::parseReal( v, 0.0f ); }
Ogre::String GetSubUvFrameCount( const CMeshParticleRenderer& r ) { return Ogre::StringConverter::toString( r.GetSettings().subUvFrameCount ); }
void SetSubUvFrameCount( CMeshParticleRenderer& r, const Ogre::String& v ) { r.GetSettings().subUvFrameCount = (unsigned int) Ogre::StringConverter::parseUnsignedInt( v, 0 ); }
Ogre::String GetSort( const CMeshParticleRenderer& r ) { return SortNames[ r.GetSettings().sort ]; }
void SetSort( CMeshParticleRenderer& r, const Ogre::String& v ) { ParseName( v, SortNames, 4, r.GetSettings().sort ); }
Ogre::String GetMaxDistance( const CMeshParticleRenderer& r ) { return Ogre::StringConverter::toString( r.GetSettings().maxCameraDistance ); }
void SetMaxDistance( CMeshParticleRenderer& r, const Ogre::String& v ) { r.GetSettings().maxCameraDistance = Ogre::StringConverter::parseReal( v, 0.0f ); }
Ogre::String GetMinDistance( const CMeshParticleRenderer& r ) { return Ogre::StringConverter::toString( r.GetSettings().minCameraDistance ); }
void SetMinDistance( CMeshParticleRenderer& r, const Ogre::String& v ) { r.GetSettings().minCameraDistance = Ogre::StringConverter::parseReal( v, 0.0f ); }
Ogre::String GetLodLevel( const CMeshParticleRenderer& r ) { return Ogre::StringConverter::toString( r.GetSettings().lodLevel ); }
void SetLodLevel( CMeshParticleRenderer& r, const Ogre::String& v ) { r.GetSettings().lodLevel = (unsigned int) Ogre::StringConverter::parseUnsignedInt( v, 0 ); }

TParameter g_referenceSize( GetReferenceSize, SetReferenceSize );
TParameter g_mesh( GetMesh, SetMesh );
TParameter g_materialOverride( GetMaterialOverride, SetMaterialOverride );
TParameter g_materialPerSubmesh( GetMaterialPerSubmesh, SetMaterialPerSubmesh );
TParameter g_facing( GetFacing, SetFacing );
TParameter g_facingAxis( GetFacingAxis, SetFacingAxis );
TParameter g_upAxis( GetUpAxis, SetUpAxis );
TParameter g_lockedAxis( GetLockedAxis, SetLockedAxis );
TParameter g_scaleMin( GetScaleMin, SetScaleMin );
TParameter g_scaleMax( GetScaleMax, SetScaleMax );
TParameter g_scaleUniform( GetScaleUniform, SetScaleUniform );
TParameter g_startRotationMin( GetStartRotationMin, SetStartRotationMin );
TParameter g_startRotationMax( GetStartRotationMax, SetStartRotationMax );
TParameter g_rotationRateMin( GetRotationRateMin, SetRotationRateMin );
TParameter g_rotationRateMax( GetRotationRateMax, SetRotationRateMax );
TParameter g_rotationOrder( GetRotationOrder, SetRotationOrder );
TParameter g_subUv( GetSubUv, SetSubUv );
TParameter g_subUvFrames( GetSubUvFrames, SetSubUvFrames );
TParameter g_subUvStart( GetSubUvStart, SetSubUvStart );
TParameter g_subUvFrameCount( GetSubUvFrameCount, SetSubUvFrameCount );
TParameter g_sort( GetSort, SetSort );
TParameter g_maxDistance( GetMaxDistance, SetMaxDistance );
TParameter g_minDistance( GetMinDistance, SetMinDistance );
TParameter g_lodLevel( GetLodLevel, SetLodLevel );

inline float
AgeOf( const Ogre::Particle* particle )
{
    return particle->mTotalTimeToLive - particle->mTimeToLive;
}

/** What one particle draws: its record and the key it is sorted by */
struct SDraw
{
    float key;
    unsigned int entry;
    unsigned int colour;
    SMeshParticleResult result;
};

bool
SortDraw( const SDraw& a, const SDraw& b )
{
    return a.key < b.key;
}

}


/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

struct CMeshParticleRenderer::SEntryState
{
    Ogre::MeshPtr mesh;
    GUCEF::vector< CMeshParticleBatch* > batches;     /**< per submesh */
    bool isPrepared;
    bool isRefused;

    SEntryState( void ) : mesh(), batches(), isPrepared( false ), isRefused( false ) {}
    ~SEntryState() { for ( size_t i=0; i<batches.size(); ++i ) OGRE_DELETE batches[ i ]; }
};

/*-------------------------------------------------------------------------*/

const Ogre::String CMeshParticleRenderer::TypeName = "gucef_mesh";

/*-------------------------------------------------------------------------*/

CMeshParticleRenderer::CMeshParticleRenderer( const Ogre::String& /* name */ )
    : Ogre::ParticleSystemRenderer()
    , m_settings()
    , m_forceCpu( false )
    , m_group( Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME )
    , m_systemMaterial()
    , m_camera( GUCEF_NULL )
    , m_parent( GUCEF_NULL )
    , m_keepLocal( false )
    , m_queueGroup( Ogre::RENDER_QUEUE_MAIN )
    , m_queuePriority( 100 )
    , m_hasPriority( false )
    , m_entries()
    , m_active()
    , m_drawn( 0 )
    , m_culled( 0 )
    , m_refused( 0 )
{GUCEF_TRACE;

    if ( createParamDictionary( "GucefMeshRenderer" ) )
    {
        Ogre::ParamDictionary* d = getParamDictionary();
        d->addParameter( Ogre::ParameterDef( "reference_size", "twice the largest distance from the origin of a mesh after its entry transform", Ogre::PT_REAL ), &g_referenceSize );
        d->addParameter( Ogre::ParameterDef( "mesh", "file [weight] [scale x y z] [rotation w x y z] [pivot x y z]; repeatable", Ogre::PT_STRING ), &g_mesh );
        d->addParameter( Ogre::ParameterDef( "material_override", "the material of every submesh", Ogre::PT_STRING ), &g_materialOverride );
        d->addParameter( Ogre::ParameterDef( "material_override_per_submesh", "the materials of the submeshes, - keeps that of the mesh", Ogre::PT_STRING ), &g_materialPerSubmesh );
        d->addParameter( Ogre::ParameterDef( "facing", "default, velocity, camera_position or camera_plane", Ogre::PT_STRING ), &g_facing );
        d->addParameter( Ogre::ParameterDef( "facing_axis", "the mesh axis that follows the facing direction", Ogre::PT_STRING ), &g_facingAxis );
        d->addParameter( Ogre::ParameterDef( "up_axis", "the mesh axis that follows the locked axis", Ogre::PT_STRING ), &g_upAxis );
        d->addParameter( Ogre::ParameterDef( "locked_axis", "x y z local|world", Ogre::PT_STRING ), &g_lockedAxis );
        d->addParameter( Ogre::ParameterDef( "scale_min", "per axis factor of the random scale", Ogre::PT_STRING ), &g_scaleMin );
        d->addParameter( Ogre::ParameterDef( "scale_max", "per axis factor of the random scale", Ogre::PT_STRING ), &g_scaleMax );
        d->addParameter( Ogre::ParameterDef( "scale_uniform", "one random factor for the three axes", Ogre::PT_STRING ), &g_scaleUniform );
        d->addParameter( Ogre::ParameterDef( "start_rotation_min", "degrees about x y z", Ogre::PT_STRING ), &g_startRotationMin );
        d->addParameter( Ogre::ParameterDef( "start_rotation_max", "degrees about x y z", Ogre::PT_STRING ), &g_startRotationMax );
        d->addParameter( Ogre::ParameterDef( "rotation_rate_min", "degrees per second about x y z", Ogre::PT_STRING ), &g_rotationRateMin );
        d->addParameter( Ogre::ParameterDef( "rotation_rate_max", "degrees per second about x y z", Ogre::PT_STRING ), &g_rotationRateMax );
        d->addParameter( Ogre::ParameterDef( "rotation_order", "xyz, xzy, yxz, yzx, zxy or zyx: the first axis is applied first", Ogre::PT_STRING ), &g_rotationOrder );
        d->addParameter( Ogre::ParameterDef( "sub_uv", "columns rows [blend]", Ogre::PT_STRING ), &g_subUv );
        d->addParameter( Ogre::ParameterDef( "sub_uv_frames_per_life", "frames shown over the life of a particle; 0: the texture coordinate index", Ogre::PT_REAL ), &g_subUvFrames );
        d->addParameter( Ogre::ParameterDef( "sub_uv_start", "the first frame", Ogre::PT_REAL ), &g_subUvStart );
        d->addParameter( Ogre::ParameterDef( "sub_uv_frame_count", "the frames the animation loops over; 0: all of the sheet", Ogre::PT_UNSIGNED_INT ), &g_subUvFrameCount );
        d->addParameter( Ogre::ParameterDef( "sort", "none, view_depth, age_ascending or age_descending", Ogre::PT_STRING ), &g_sort );
        d->addParameter( Ogre::ParameterDef( "max_camera_distance", "particles farther from the camera are not drawn; 0: off", Ogre::PT_REAL ), &g_maxDistance );
        d->addParameter( Ogre::ParameterDef( "min_camera_distance", "particles closer to the camera are not drawn; 0: off", Ogre::PT_REAL ), &g_minDistance );
        d->addParameter( Ogre::ParameterDef( "lod_level", "the level of detail of the meshes", Ogre::PT_UNSIGNED_INT ), &g_lodLevel );
    }
}

/*-------------------------------------------------------------------------*/

CMeshParticleRenderer::~CMeshParticleRenderer()
{GUCEF_TRACE;

    ClearBatches();
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::ClearBatches( void )
{GUCEF_TRACE;

    m_active.clear();
    for ( size_t i=0; i<m_entries.size(); ++i )
        OGRE_DELETE m_entries[ i ];
    m_entries.clear();
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CMeshParticleRenderer::getType( void ) const
{GUCEF_TRACE;

    return TypeName;
}

/*-------------------------------------------------------------------------*/

SMeshParticleSettings&
CMeshParticleRenderer::GetSettings( void )
{GUCEF_TRACE;

    // the settings changed: the meshes and batches are made again at the next update
    ClearBatches();
    return m_settings;
}

/*-------------------------------------------------------------------------*/

const SMeshParticleSettings&
CMeshParticleRenderer::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

bool
CMeshParticleRenderer::AddMeshEntry( const Ogre::String& value )
{GUCEF_TRACE;

    std::istringstream in( value );
    SMeshParticleEntry entry;
    if ( !( in >> entry.mesh ) )
        return false;
    Ogre::String token;
    bool isFirst = true;
    while ( in >> token )
    {
        float v[ 4 ];
        const std::streampos at = in.tellg();
        if ( "scale" == token )
        {
            if ( !( in >> v[ 0 ] >> v[ 1 ] >> v[ 2 ] ) ) return false;
            entry.scale = Ogre::Vector3( v[ 0 ], v[ 1 ], v[ 2 ] );
        }
        else if ( "rotation" == token )
        {
            if ( !( in >> v[ 0 ] >> v[ 1 ] >> v[ 2 ] >> v[ 3 ] ) ) return false;
            entry.rotation = Ogre::Quaternion( v[ 0 ], v[ 1 ], v[ 2 ], v[ 3 ] );     // w x y z
            entry.rotation.normalise();
        }
        else if ( "pivot" == token )
        {
            if ( !( in >> v[ 0 ] >> v[ 1 ] >> v[ 2 ] ) ) return false;
            entry.pivot = Ogre::Vector3( v[ 0 ], v[ 1 ], v[ 2 ] );
        }
        else if ( "materials" == token )
        {
            // the rest of the value: a material per submesh, - keeps the material the mesh has
            Ogre::String name;
            while ( in >> name )
                entry.materials.push_back( "-" == name ? Ogre::String() : name );
        }
        else if ( isFirst )
        {
            // the weight
            in.seekg( at );
            std::istringstream number( token );
            if ( !( number >> entry.weight ) )
                return false;
        }
        else
            return false;
        isFirst = false;
    }
    ClearBatches();
    m_settings.entries.push_back( entry );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::SetForceCpuExpansion( bool force )
{GUCEF_TRACE;

    if ( force != m_forceCpu )
        ClearBatches();
    m_forceCpu = force;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::SetResourceGroup( const Ogre::String& group )
{GUCEF_TRACE;

    m_group = group;
}

/*-------------------------------------------------------------------------*/

bool
CMeshParticleRenderer::PrepareEntry( unsigned int entry )
{GUCEF_TRACE;

    if ( m_entries.size() < m_settings.entries.size() )
    {
        const size_t before = m_entries.size();
        m_entries.resize( m_settings.entries.size(), GUCEF_NULL );
        for ( size_t i=before; i<m_entries.size(); ++i )
            m_entries[ i ] = OGRE_NEW SEntryState();
    }
    SEntryState& state = *m_entries[ entry ];
    if ( state.isPrepared )
        return !state.isRefused;
    state.isPrepared = true;
    state.isRefused = true;

    const SMeshParticleEntry& description = m_settings.entries[ entry ];
    try
    {
        const bool isCpu = m_forceCpu || ( GUCEF_NULL != Ogre::Root::getSingletonPtr() && GUCEF_NULL != Ogre::Root::getSingleton().getRenderSystem() &&
                           !Ogre::Root::getSingleton().getRenderSystem()->getCapabilities()->hasCapability( Ogre::RSC_VERTEX_BUFFER_INSTANCE_DATA ) );
        Ogre::MeshManager& meshes = Ogre::MeshManager::getSingleton();
        state.mesh = meshes.getByName( description.mesh, m_group );
        if ( !state.mesh && isCpu )
        {
            // the copies per particle are made from the vertex data: the buffers are kept readable
            state.mesh = meshes.create( description.mesh, Ogre::ResourceGroupManager::getSingleton().findGroupContainingResource( description.mesh ) );
            state.mesh->setVertexBufferPolicy( Ogre::HBU_GPU_ONLY, true );
            state.mesh->setIndexBufferPolicy( Ogre::HBU_GPU_ONLY, true );
        }
        if ( !state.mesh )
        {
            // the file is in the group that holds it, which need not be the group of the material of the system
            Ogre::String group = m_group;
            Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
            if ( group == Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME || !groups.resourceExists( group, description.mesh ) )
                group = groups.findGroupContainingResource( description.mesh );
            state.mesh = meshes.load( description.mesh, group );
        }
        else
            state.mesh->load();
        if ( !state.mesh )
            return false;

        const unsigned int texCoord = CMeshParticleBatch::GetFirstFreeTexCoord( *state.mesh );
        if ( !CMeshParticleBatch::FitsTexCoords( texCoord, m_settings.subUvBlend ) )
        {
            ++m_refused;
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucef_mesh: the mesh " << description.mesh << " uses " << texCoord << " texture coordinate sets: the instance data of a particle needs "
                << ( m_settings.subUvBlend ? 6 : 5 ) << " more and there are 8 in all; the mesh is not drawn" );
            return false;
        }
        for ( unsigned int s=0; s<state.mesh->getNumSubMeshes(); ++s )
        {
            CMeshParticleBatch* batch = OGRE_NEW CMeshParticleBatch( state.mesh, s, m_settings.lodLevel, texCoord, m_settings.subUvBlend, m_forceCpu );
            state.batches.push_back( batch );
            if ( !batch->IsValid() )
            {
                ++m_refused;
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucef_mesh: submesh " << s << " of " << description.mesh << " cannot be drawn per particle" );
                continue;
            }
            Ogre::MaterialPtr material;
            const Ogre::SubMesh* subMesh = state.mesh->getSubMesh( s );
            Ogre::String name;
            if ( s < description.materials.size() )
                name = description.materials[ s ];
            if ( name.empty() && m_settings.overrideMaterials.size() == 1 )
                name = m_settings.overrideMaterials[ 0 ];
            else
            if ( name.empty() && !m_settings.overrideMaterials.empty() )
                name = m_settings.overrideMaterials[ std::min< size_t >( s, m_settings.overrideMaterials.size() - 1 ) ];
            if ( name.empty() )
                name = subMesh->getMaterialName();
            if ( !name.empty() )
            {
                material = Ogre::MaterialManager::getSingleton().getByName( name, m_group );
                if ( !material )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucef_mesh: the material " << name << " of submesh " << s << " of " << description.mesh << " does not exist" );
            }
            if ( !material )
                material = m_systemMaterial;
            batch->SetMaterialPtr( material );
        }
        state.isRefused = false;
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        ++m_refused;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucef_mesh: the mesh " << description.mesh << " cannot be used: " << e.getDescription() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::_updateRenderQueue( Ogre::RenderQueue* queue, std::vector< Ogre::Particle* >& currentParticles, bool /* cullIndividually */ )
{GUCEF_TRACE;

    m_active.clear();
    m_drawn = 0;
    m_culled = 0;
    if ( m_settings.entries.empty() || currentParticles.empty() )
        return;

    // the camera and the locked axis in the space of the particles
    SMeshParticleSettings localSettings;
    const SMeshParticleSettings* settings = &m_settings;
    Ogre::Vector3 cameraPosition = GUCEF_NULL != m_camera ? m_camera->getDerivedPosition() : Ogre::Vector3::ZERO;
    Ogre::Vector3 cameraForward = GUCEF_NULL != m_camera ? m_camera->getDerivedDirection() : -Ogre::Vector3::UNIT_Z;
    if ( GUCEF_NULL != m_parent )
    {
        if ( m_keepLocal )
        {
            cameraPosition = m_parent->convertWorldToLocalPosition( cameraPosition );
            cameraForward = m_parent->convertWorldToLocalDirection( cameraForward, true );
            if ( m_settings.lockedAxisEnabled && m_settings.lockedAxisWorld )
            {
                localSettings = m_settings;
                localSettings.lockedAxis = m_parent->convertWorldToLocalDirection( m_settings.lockedAxis, true );
                settings = &localSettings;
            }
        }
        else if ( m_settings.lockedAxisEnabled && !m_settings.lockedAxisWorld )
        {
            localSettings = m_settings;
            localSettings.lockedAxis = m_parent->convertLocalToWorldDirection( m_settings.lockedAxis, true );
            settings = &localSettings;
        }
    }

    GUCEF::vector< SDraw > draws;
    draws.reserve( currentParticles.size() );
    Ogre::Vector3 centre = Ogre::Vector3::ZERO;
    for ( size_t i=0; i<currentParticles.size(); ++i )
    {
        const Ogre::Particle* particle = currentParticles[ i ];
        const float distance = ( particle->mPosition - cameraPosition ).length();
        if ( ( m_settings.maxCameraDistance > 0.0f && distance > m_settings.maxCameraDistance ) ||
             ( m_settings.minCameraDistance > 0.0f && distance < m_settings.minCameraDistance ) )
        {
            ++m_culled;
            continue;
        }
        SMeshParticleInput input;
        input.position = particle->mPosition;
        input.direction = particle->mDirection;
        input.width = particle->mWidth;
        input.age = AgeOf( particle );
        input.totalLife = particle->mTotalTimeToLive;
        input.texcoordIndex = particle->mTexcoordIndex;
        input.cameraPosition = cameraPosition;
        input.cameraForward = cameraForward;
        input.SetRandomsOf( particle );
        SDraw draw;
        CMeshParticleTransform::Compute( *settings, input, draw.result );
        draw.entry = draw.result.entry;
        draw.colour = particle->mColour;
        switch ( m_settings.sort )
        {
            case MESHSORT_VIEW_DEPTH: draw.key = -distance; break;
            case MESHSORT_AGE_ASCENDING: draw.key = input.age; break;
            case MESHSORT_AGE_DESCENDING: draw.key = -input.age; break;
            default: draw.key = 0.0f; break;
        }
        centre += particle->mPosition;
        draws.push_back( draw );
    }
    if ( draws.empty() )
        return;
    if ( MESHSORT_NONE != m_settings.sort )
        std::stable_sort( draws.begin(), draws.end(), SortDraw );
    centre /= (float) draws.size();
    if ( m_keepLocal && GUCEF_NULL != m_parent )
        centre = m_parent->convertLocalToWorldPosition( centre );

    // the batches of the entries that are drawn
    GUCEF::vector< bool > isUsed( m_settings.entries.size(), false );
    for ( size_t i=0; i<draws.size(); ++i )
        isUsed[ draws[ i ].entry ] = true;
    for ( unsigned int e=0; e<m_settings.entries.size(); ++e )
    {
        if ( !isUsed[ e ] || !PrepareEntry( e ) )
        {
            isUsed[ e ] = false;
            continue;
        }
        const SEntryState& state = *m_entries[ e ];
        for ( size_t b=0; b<state.batches.size(); ++b )
            if ( state.batches[ b ]->IsValid() )
            {
                state.batches[ b ]->Begin();
                state.batches[ b ]->SetSpace( m_parent, m_keepLocal );
                state.batches[ b ]->SetViewCentre( centre );
            }
    }
    for ( size_t i=0; i<draws.size(); ++i )
    {
        const SDraw& draw = draws[ i ];
        if ( !isUsed[ draw.entry ] )
            continue;
        const SEntryState& state = *m_entries[ draw.entry ];
        for ( size_t b=0; b<state.batches.size(); ++b )
            if ( state.batches[ b ]->IsValid() )
                state.batches[ b ]->Add( draw.result.rows, draw.result.uvRect, draw.result.blend, draw.colour );
        ++m_drawn;
    }
    for ( unsigned int e=0; e<m_settings.entries.size(); ++e )
    {
        if ( !isUsed[ e ] )
            continue;
        const SEntryState& state = *m_entries[ e ];
        for ( size_t b=0; b<state.batches.size(); ++b )
        {
            CMeshParticleBatch* batch = state.batches[ b ];
            if ( !batch->IsValid() )
                continue;
            batch->End();
            if ( !batch->IsValid() || 0 == batch->GetInstanceCount() )
                continue;
            m_active.push_back( batch );
            if ( m_hasPriority )
                queue->addRenderable( batch, m_queueGroup, m_queuePriority );
            else
                queue->addRenderable( batch, m_queueGroup );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::_setMaterial( Ogre::MaterialPtr& material )
{GUCEF_TRACE;

    m_systemMaterial = material;
    if ( material )
        m_group = material->getGroup();
    ClearBatches();
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::_notifyCurrentCamera( Ogre::Camera* camera )
{GUCEF_TRACE;

    m_camera = camera;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::_notifyAttached( Ogre::Node* parent, bool /* isTagPoint */ )
{GUCEF_TRACE;

    m_parent = parent;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::_notifyParticleQuota( size_t /* quota */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::_notifyDefaultDimensions( Ogre::Real /* width */, Ogre::Real /* height */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::setRenderQueueGroup( Ogre::uint8 queueId )
{GUCEF_TRACE;

    m_queueGroup = queueId;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::setRenderQueueGroupAndPriority( Ogre::uint8 queueId, Ogre::ushort priority )
{GUCEF_TRACE;

    m_queueGroup = queueId;
    m_queuePriority = priority;
    m_hasPriority = true;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::setKeepParticlesInLocalSpace( bool keepLocal )
{GUCEF_TRACE;

    m_keepLocal = keepLocal;
}

/*-------------------------------------------------------------------------*/

Ogre::SortMode
CMeshParticleRenderer::_getSortMode( void ) const
{GUCEF_TRACE;

    return Ogre::SM_DISTANCE;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::visitRenderables( Ogre::Renderable::Visitor* visitor, bool /* debugRenderables */ )
{GUCEF_TRACE;

    for ( size_t e=0; e<m_entries.size(); ++e )
        for ( size_t b=0; b<m_entries[ e ]->batches.size(); ++b )
            visitor->visit( m_entries[ e ]->batches[ b ], 0, false );
}

/*-------------------------------------------------------------------------*/

size_t
CMeshParticleRenderer::GetBatchCount( void ) const
{GUCEF_TRACE;

    return m_active.size();
}

/*-------------------------------------------------------------------------*/

const CMeshParticleBatch*
CMeshParticleRenderer::GetBatch( size_t index ) const
{GUCEF_TRACE;

    return index < m_active.size() ? m_active[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

unsigned int
CMeshParticleRenderer::GetDrawnCount( void ) const
{GUCEF_TRACE;

    return m_drawn;
}

/*-------------------------------------------------------------------------*/

unsigned int
CMeshParticleRenderer::GetCulledCount( void ) const
{GUCEF_TRACE;

    return m_culled;
}

/*-------------------------------------------------------------------------*/

unsigned int
CMeshParticleRenderer::GetRefusedEntryCount( void ) const
{GUCEF_TRACE;

    return m_refused;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
