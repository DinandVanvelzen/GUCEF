/*
 *  OgrePlugin_GucefParticleFX: Ogre plugin with the particle affectors of GUCEF: curves over the age, drag and vortex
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

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTMESHPARTICLEPARAMETERS_H
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTMESHPARTICLEPARAMETERS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <stdlib.h>
#include <ctype.h>

#include "OgreStringConverter.h"
#include "OgreStringInterface.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H
#include "OgrePlugin_GucefParticleFX_CTParameter.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLETRANSFORM_H
#include "OgrePlugin_GucefParticleFX_CMeshParticleTransform.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLETRANSFORM_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLETRANSFORM_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The script parameters of the renderer "gucef_mesh" of both lines, for a renderer 'T' that has its SMeshParticleSettings behind
 *  GetSettings() and takes the entries with AddMeshEntry().
 */
template< class T >
class CTMeshParticleParameters
{
    public:

    static void AddTo( Ogre::ParamDictionary& dictionary )
    {
        static CTParameter< T > referenceSize( GetReferenceSize, SetReferenceSize );
        static CTParameter< T > mesh( GetMesh, SetMesh );
        static CTParameter< T > materialOverride( GetMaterialOverride, SetMaterialOverride );
        static CTParameter< T > materialPerSubmesh( GetMaterialPerSubmesh, SetMaterialPerSubmesh );
        static CTParameter< T > facing( GetFacing, SetFacing );
        static CTParameter< T > facingAxis( GetFacingAxis, SetFacingAxis );
        static CTParameter< T > upAxis( GetUpAxis, SetUpAxis );
        static CTParameter< T > lockedAxis( GetLockedAxis, SetLockedAxis );
        static CTParameter< T > scaleMin( GetScaleMin, SetScaleMin );
        static CTParameter< T > scaleMax( GetScaleMax, SetScaleMax );
        static CTParameter< T > scaleUniform( GetScaleUniform, SetScaleUniform );
        static CTParameter< T > startRotationMin( GetStartRotationMin, SetStartRotationMin );
        static CTParameter< T > startRotationMax( GetStartRotationMax, SetStartRotationMax );
        static CTParameter< T > rotationRateMin( GetRotationRateMin, SetRotationRateMin );
        static CTParameter< T > rotationRateMax( GetRotationRateMax, SetRotationRateMax );
        static CTParameter< T > rotationOrder( GetRotationOrder, SetRotationOrder );
        static CTParameter< T > subUv( GetSubUv, SetSubUv );
        static CTParameter< T > subUvFrames( GetSubUvFrames, SetSubUvFrames );
        static CTParameter< T > subUvStart( GetSubUvStart, SetSubUvStart );
        static CTParameter< T > subUvFrameCount( GetSubUvFrameCount, SetSubUvFrameCount );
        static CTParameter< T > sort( GetSort, SetSort );
        static CTParameter< T > maxDistance( GetMaxDistance, SetMaxDistance );
        static CTParameter< T > minDistance( GetMinDistance, SetMinDistance );
        static CTParameter< T > lodLevel( GetLodLevel, SetLodLevel );
        dictionary.addParameter( Ogre::ParameterDef( "reference_size", "twice the largest distance from the origin of a mesh after its entry transform", Ogre::PT_REAL ), &referenceSize );
        dictionary.addParameter( Ogre::ParameterDef( "mesh", "file [weight] [scale x y z] [rotation w x y z] [pivot x y z]; repeatable", Ogre::PT_STRING ), &mesh );
        dictionary.addParameter( Ogre::ParameterDef( "material_override", "the material of every submesh", Ogre::PT_STRING ), &materialOverride );
        dictionary.addParameter( Ogre::ParameterDef( "material_override_per_submesh", "the materials of the submeshes, - keeps that of the mesh", Ogre::PT_STRING ), &materialPerSubmesh );
        dictionary.addParameter( Ogre::ParameterDef( "facing", "default, velocity, camera_position or camera_plane", Ogre::PT_STRING ), &facing );
        dictionary.addParameter( Ogre::ParameterDef( "facing_axis", "the mesh axis that follows the facing direction", Ogre::PT_STRING ), &facingAxis );
        dictionary.addParameter( Ogre::ParameterDef( "up_axis", "the mesh axis that follows the locked axis", Ogre::PT_STRING ), &upAxis );
        dictionary.addParameter( Ogre::ParameterDef( "locked_axis", "x y z local|world", Ogre::PT_STRING ), &lockedAxis );
        dictionary.addParameter( Ogre::ParameterDef( "scale_min", "per axis factor of the random scale", Ogre::PT_STRING ), &scaleMin );
        dictionary.addParameter( Ogre::ParameterDef( "scale_max", "per axis factor of the random scale", Ogre::PT_STRING ), &scaleMax );
        dictionary.addParameter( Ogre::ParameterDef( "scale_uniform", "one random factor for the three axes", Ogre::PT_STRING ), &scaleUniform );
        dictionary.addParameter( Ogre::ParameterDef( "start_rotation_min", "degrees about x y z", Ogre::PT_STRING ), &startRotationMin );
        dictionary.addParameter( Ogre::ParameterDef( "start_rotation_max", "degrees about x y z", Ogre::PT_STRING ), &startRotationMax );
        dictionary.addParameter( Ogre::ParameterDef( "rotation_rate_min", "degrees per second about x y z", Ogre::PT_STRING ), &rotationRateMin );
        dictionary.addParameter( Ogre::ParameterDef( "rotation_rate_max", "degrees per second about x y z", Ogre::PT_STRING ), &rotationRateMax );
        dictionary.addParameter( Ogre::ParameterDef( "rotation_order", "xyz, xzy, yxz, yzx, zxy or zyx: the first axis is applied first", Ogre::PT_STRING ), &rotationOrder );
        dictionary.addParameter( Ogre::ParameterDef( "sub_uv", "columns rows [blend]", Ogre::PT_STRING ), &subUv );
        dictionary.addParameter( Ogre::ParameterDef( "sub_uv_frames_per_life", "frames shown over the life of a particle; 0: the texture coordinate index", Ogre::PT_REAL ), &subUvFrames );
        dictionary.addParameter( Ogre::ParameterDef( "sub_uv_start", "the first frame", Ogre::PT_REAL ), &subUvStart );
        dictionary.addParameter( Ogre::ParameterDef( "sub_uv_frame_count", "the frames the animation loops over; 0: all of the sheet", Ogre::PT_UNSIGNED_INT ), &subUvFrameCount );
        dictionary.addParameter( Ogre::ParameterDef( "sort", "none, view_depth, age_ascending or age_descending", Ogre::PT_STRING ), &sort );
        dictionary.addParameter( Ogre::ParameterDef( "max_camera_distance", "particles farther from the camera are not drawn; 0: off", Ogre::PT_REAL ), &maxDistance );
        dictionary.addParameter( Ogre::ParameterDef( "min_camera_distance", "particles closer to the camera are not drawn; 0: off", Ogre::PT_REAL ), &minDistance );
        dictionary.addParameter( Ogre::ParameterDef( "lod_level", "the level of detail of the meshes", Ogre::PT_UNSIGNED_INT ), &lodLevel );
    }

    private:

    /** Advances past ASCII whitespace and returns the start/end of the next token; false when none remains */
    static bool NextToken( const char*& cursor, const char*& tokenStart, const char*& tokenEnd )
    {
        while ( '\0' != *cursor && isspace( (unsigned char) *cursor ) )
            ++cursor;
        if ( '\0' == *cursor )
            return false;
        tokenStart = cursor;
        while ( '\0' != *cursor && !isspace( (unsigned char) *cursor ) )
            ++cursor;
        tokenEnd = cursor;
        return true;
    }

    /** Reads up to 'count' numbers from the start of 'text'; returns how many were read */
    static size_t ReadNumbers( const Ogre::String& text, float* values, size_t count )
    {
        const char* cursor = text.c_str();
        size_t n = 0;
        while ( n < count )
        {
            while ( '\0' != *cursor && isspace( (unsigned char) *cursor ) )
                ++cursor;
            if ( '\0' == *cursor )
                break;
            char* end = GUCEF_NULL;
            const float parsed = strtof( cursor, &end );
            if ( end == cursor )
                break;
            values[ n++ ] = parsed;
            cursor = end;
        }
        return n;
    }

    static bool ParseVector3( const Ogre::String& text, Ogre::Vector3& out )
    {
        float v[ 3 ];
        if ( 3 != ReadNumbers( text, v, 3 ) )
            return false;
        out = Ogre::Vector3( v[ 0 ], v[ 1 ], v[ 2 ] );
        return true;
    }

    static Ogre::String ToText( const Ogre::Vector3& v )
    {
        return Ogre::StringConverter::toString( v );
    }

    static bool ParseBool( const Ogre::String& text )
    {
        return "true" == text || "on" == text || "yes" == text || "1" == text;
    }

    static const char* const* GetFacingNames( void ) { static const char* const names[] = { "default", "velocity", "camera_position", "camera_plane" }; return names; }
    static const char* const* GetOrderNames( void ) { static const char* const names[] = { "xyz", "xzy", "yxz", "yzx", "zxy", "zyx" }; return names; }
    static const char* const* GetSortNames( void ) { static const char* const names[] = { "none", "view_depth", "age_ascending", "age_descending" }; return names; }

    template< class E >
    static bool ParseName( const Ogre::String& text, const char* const* names, unsigned int count, E& out )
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

    static Ogre::String GetReferenceSize( const T& r ) { return Ogre::StringConverter::toString( r.GetSettings().referenceSize ); }
    static void SetReferenceSize( T& r, const Ogre::String& v ) { r.GetSettings().referenceSize = Ogre::StringConverter::parseReal( v, 1.0f ); }
    static Ogre::String GetMesh( const T& r ) { return r.GetSettings().entries.empty() ? Ogre::String() : r.GetSettings().entries[ 0 ].mesh; }
    static void SetMesh( T& r, const Ogre::String& v ) { if ( !r.AddMeshEntry( v ) ) GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucef_mesh: the mesh entry \"" << v << "\" does not parse" ); }
    static Ogre::String GetMaterialOverride( const T& r ) { return r.GetSettings().overrideMaterials.empty() ? Ogre::String() : r.GetSettings().overrideMaterials[ 0 ]; }
    static void SetMaterialOverride( T& r, const Ogre::String& v ) { r.GetSettings().overrideMaterials.assign( 1, v ); }
    static Ogre::String GetMaterialPerSubmesh( const T& r )
    {
        Ogre::String text;
        for ( size_t i=0; i<r.GetSettings().overrideMaterials.size(); ++i )
            text += ( 0 == i ? "" : " " ) + r.GetSettings().overrideMaterials[ i ];
        return text;
    }
    static void SetMaterialPerSubmesh( T& r, const Ogre::String& v )
    {
        r.GetSettings().overrideMaterials.clear();
        const char* cursor = v.c_str();
        const char* tokenStart = GUCEF_NULL;
        const char* tokenEnd = GUCEF_NULL;
        while ( NextToken( cursor, tokenStart, tokenEnd ) )
        {
            const size_t len = (size_t) ( tokenEnd - tokenStart );
            if ( 1 == len && '-' == *tokenStart )
                r.GetSettings().overrideMaterials.push_back( Ogre::String() );
            else
                r.GetSettings().overrideMaterials.push_back( Ogre::String( tokenStart, len ) );
        }
    }
    static Ogre::String GetFacing( const T& r ) { return GetFacingNames()[ r.GetSettings().facing ]; }
    static void SetFacing( T& r, const Ogre::String& v ) { ParseName( v, GetFacingNames(), 4, r.GetSettings().facing ); }
    static Ogre::String GetFacingAxis( const T& r ) { return ToText( r.GetSettings().facingAxis ); }
    static void SetFacingAxis( T& r, const Ogre::String& v ) { ParseVector3( v, r.GetSettings().facingAxis ); }
    static Ogre::String GetUpAxis( const T& r ) { return ToText( r.GetSettings().upAxis ); }
    static void SetUpAxis( T& r, const Ogre::String& v ) { ParseVector3( v, r.GetSettings().upAxis ); }
    static Ogre::String GetLockedAxis( const T& r ) { return r.GetSettings().lockedAxisEnabled ? ToText( r.GetSettings().lockedAxis ) + ( r.GetSettings().lockedAxisWorld ? " world" : " local" ) : Ogre::String(); }
    static void SetLockedAxis( T& r, const Ogre::String& v )
    {
        const char* cursor = v.c_str();
        float values[ 3 ] = { 0.0f, 0.0f, 0.0f };
        for ( size_t i=0; i<3; ++i )
        {
            while ( '\0' != *cursor && isspace( (unsigned char) *cursor ) )
                ++cursor;
            char* end = GUCEF_NULL;
            values[ i ] = strtof( cursor, &end );
            if ( end == cursor )
                return;
            cursor = end;
        }
        const char* tokenStart = GUCEF_NULL;
        const char* tokenEnd = GUCEF_NULL;
        const bool isWorld = NextToken( cursor, tokenStart, tokenEnd ) && 5 == ( tokenEnd - tokenStart ) && 0 == memcmp( tokenStart, "world", 5 );
        r.GetSettings().lockedAxis = Ogre::Vector3( values[ 0 ], values[ 1 ], values[ 2 ] );
        r.GetSettings().lockedAxisWorld = isWorld;
        r.GetSettings().lockedAxisEnabled = r.GetSettings().lockedAxis.squaredLength() > 0.0f;
    }
    static Ogre::String GetScaleMin( const T& r ) { return ToText( r.GetSettings().scaleMin ); }
    static void SetScaleMin( T& r, const Ogre::String& v ) { ParseVector3( v, r.GetSettings().scaleMin ); }
    static Ogre::String GetScaleMax( const T& r ) { return ToText( r.GetSettings().scaleMax ); }
    static void SetScaleMax( T& r, const Ogre::String& v ) { ParseVector3( v, r.GetSettings().scaleMax ); }
    static Ogre::String GetScaleUniform( const T& r ) { return r.GetSettings().scaleUniform ? "true" : "false"; }
    static void SetScaleUniform( T& r, const Ogre::String& v ) { r.GetSettings().scaleUniform = ParseBool( v ); }
    static Ogre::String GetStartRotationMin( const T& r ) { return ToText( r.GetSettings().startRotationMin ); }
    static void SetStartRotationMin( T& r, const Ogre::String& v ) { ParseVector3( v, r.GetSettings().startRotationMin ); }
    static Ogre::String GetStartRotationMax( const T& r ) { return ToText( r.GetSettings().startRotationMax ); }
    static void SetStartRotationMax( T& r, const Ogre::String& v ) { ParseVector3( v, r.GetSettings().startRotationMax ); }
    static Ogre::String GetRotationRateMin( const T& r ) { return ToText( r.GetSettings().rotationRateMin ); }
    static void SetRotationRateMin( T& r, const Ogre::String& v ) { ParseVector3( v, r.GetSettings().rotationRateMin ); }
    static Ogre::String GetRotationRateMax( const T& r ) { return ToText( r.GetSettings().rotationRateMax ); }
    static void SetRotationRateMax( T& r, const Ogre::String& v ) { ParseVector3( v, r.GetSettings().rotationRateMax ); }
    static Ogre::String GetRotationOrder( const T& r ) { return GetOrderNames()[ r.GetSettings().rotationOrder ]; }
    static void SetRotationOrder( T& r, const Ogre::String& v ) { ParseName( v, GetOrderNames(), 6, r.GetSettings().rotationOrder ); }
    static Ogre::String GetSubUv( const T& r )
    {
        return Ogre::StringConverter::toString( r.GetSettings().subUvColumns ) + " " + Ogre::StringConverter::toString( r.GetSettings().subUvRows ) + ( r.GetSettings().subUvBlend ? " blend" : "" );
    }
    static void SetSubUv( T& r, const Ogre::String& v )
    {
        const char* cursor = v.c_str();
        char* end = GUCEF_NULL;
        while ( '\0' != *cursor && isspace( (unsigned char) *cursor ) )
            ++cursor;
        if ( '-' == *cursor )
            return;
        const unsigned long columns = strtoul( cursor, &end, 10 );
        if ( end == cursor || 0 == columns )
            return;
        cursor = end;
        while ( '\0' != *cursor && isspace( (unsigned char) *cursor ) )
            ++cursor;
        if ( '-' == *cursor )
            return;
        const unsigned long rows = strtoul( cursor, &end, 10 );
        if ( end == cursor || 0 == rows )
            return;
        cursor = end;
        const char* tokenStart = GUCEF_NULL;
        const char* tokenEnd = GUCEF_NULL;
        const bool isBlend = NextToken( cursor, tokenStart, tokenEnd ) && 5 == ( tokenEnd - tokenStart ) && 0 == memcmp( tokenStart, "blend", 5 );
        r.GetSettings().subUvColumns = (unsigned int) columns;
        r.GetSettings().subUvRows = (unsigned int) rows;
        r.GetSettings().subUvBlend = isBlend;
    }
    static Ogre::String GetSubUvFrames( const T& r ) { return Ogre::StringConverter::toString( r.GetSettings().subUvFramesPerLife ); }
    static void SetSubUvFrames( T& r, const Ogre::String& v ) { r.GetSettings().subUvFramesPerLife = Ogre::StringConverter::parseReal( v, 0.0f ); }
    static Ogre::String GetSubUvStart( const T& r ) { return Ogre::StringConverter::toString( r.GetSettings().subUvStart ); }
    static void SetSubUvStart( T& r, const Ogre::String& v ) { r.GetSettings().subUvStart = Ogre::StringConverter::parseReal( v, 0.0f ); }
    static Ogre::String GetSubUvFrameCount( const T& r ) { return Ogre::StringConverter::toString( r.GetSettings().subUvFrameCount ); }
    static void SetSubUvFrameCount( T& r, const Ogre::String& v ) { r.GetSettings().subUvFrameCount = (unsigned int) Ogre::StringConverter::parseUnsignedInt( v, 0 ); }
    static Ogre::String GetSort( const T& r ) { return GetSortNames()[ r.GetSettings().sort ]; }
    static void SetSort( T& r, const Ogre::String& v ) { ParseName( v, GetSortNames(), 4, r.GetSettings().sort ); }
    static Ogre::String GetMaxDistance( const T& r ) { return Ogre::StringConverter::toString( r.GetSettings().maxCameraDistance ); }
    static void SetMaxDistance( T& r, const Ogre::String& v ) { r.GetSettings().maxCameraDistance = Ogre::StringConverter::parseReal( v, 0.0f ); }
    static Ogre::String GetMinDistance( const T& r ) { return Ogre::StringConverter::toString( r.GetSettings().minCameraDistance ); }
    static void SetMinDistance( T& r, const Ogre::String& v ) { r.GetSettings().minCameraDistance = Ogre::StringConverter::parseReal( v, 0.0f ); }
    static Ogre::String GetLodLevel( const T& r ) { return Ogre::StringConverter::toString( r.GetSettings().lodLevel ); }
    static void SetLodLevel( T& r, const Ogre::String& v ) { r.GetSettings().lodLevel = (unsigned int) Ogre::StringConverter::parseUnsignedInt( v, 0 ); }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTMESHPARTICLEPARAMETERS_H ? */
