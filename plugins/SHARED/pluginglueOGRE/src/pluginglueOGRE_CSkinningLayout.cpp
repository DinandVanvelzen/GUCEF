/*
 *  pluginglueOGRE: The vertex layout and the limits of the skinning with more than four influences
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

#include "OgreVertexIndexData.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "pluginglueOGRE_CSkinningLayout.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CSkinningLayout::HasLayout( const Ogre::VertexDeclaration& declaration )
{GUCEF_TRACE;

    const Ogre::VertexElement* indices = declaration.findElementBySemantic( Ogre::VES_BLEND_INDICES );
    const Ogre::VertexElement* weights = declaration.findElementBySemantic( Ogre::VES_BLEND_WEIGHTS );
    return GUCEF_NULL != indices && GUCEF_NULL != weights && Ogre::VET_USHORT4 == indices->getType() && Ogre::VET_FLOAT4 == weights->getType();
}

/*-------------------------------------------------------------------------*/

UInt32
CSkinningLayout::GetGroupCount( UInt32 influences )
{GUCEF_TRACE;

    if ( influences > (UInt32) MaxInfluences )
        return 0;
    return influences <= (UInt32) InfluencesPerGroup ? 1 : ( influences + (UInt32) InfluencesPerGroup - 1 ) / (UInt32) InfluencesPerGroup;
}

/*-------------------------------------------------------------------------*/

UInt32
CSkinningLayout::GetExtraSetCount( UInt32 influences )
{GUCEF_TRACE;

    const UInt32 groups = GetGroupCount( influences );
    return groups > 1 ? 2 * ( groups - 1 ) : 0;
}

/*-------------------------------------------------------------------------*/

bool
CSkinningLayout::ChooseExtraSets( UInt32 textureSets, UInt32 influences, TSetVector& sets, CORE::CString& problem )
{GUCEF_TRACE;

    sets.clear();
    if ( influences > (UInt32) MaxInfluences )
    {
        problem = CORE::UInt32ToString( influences ) + " influences per vertex: at most " + CORE::UInt32ToString( (UInt32) MaxInfluences ) + " are supported";
        return false;
    }
    const UInt32 needed = GetExtraSetCount( influences );
    for ( UInt32 set=textureSets; set<(UInt32) MaxTexCoordSets && sets.size() < needed; ++set )
    {
        if ( set != (UInt32) TangentSet )
            sets.push_back( set );
    }
    if ( sets.size() < needed )
    {
        problem = CORE::UInt32ToString( influences ) + " influences per vertex take " + CORE::UInt32ToString( needed ) + " texture coordinate sets in the vertex and the mesh has " +
                  CORE::UInt32ToString( textureSets ) + " texture coordinate set(s) of its own: " + CORE::UInt32ToString( (UInt32) sets.size() ) + " are free (the sets go up to " +
                  CORE::UInt32ToString( (UInt32) MaxTexCoordSets - 1 ) + ", set " + CORE::UInt32ToString( (UInt32) TangentSet ) + " is the attribute of the tangent)";
        sets.clear();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkinningLayout::IsValidSets( UInt32 influences, const TSetVector& sets, bool withTangents, CORE::CString& problem )
{GUCEF_TRACE;

    if ( influences < 1 || influences > (UInt32) MaxInfluences )
    {
        problem = "the influences are 1 to " + CORE::UInt32ToString( (UInt32) MaxInfluences ) + ", not " + CORE::UInt32ToString( influences );
        return false;
    }
    if ( sets.size() != GetExtraSetCount( influences ) )
    {
        problem = CORE::UInt32ToString( influences ) + " influences take " + CORE::UInt32ToString( GetExtraSetCount( influences ) ) + " texture coordinate sets, not " + CORE::UInt32ToString( (UInt32) sets.size() );
        return false;
    }
    for ( size_t i=0; i<sets.size(); ++i )
    {
        if ( sets[ i ] >= (UInt32) MaxTexCoordSets )
        {
            problem = "the texture coordinate set " + CORE::UInt32ToString( sets[ i ] ) + " does not exist (0 to " + CORE::UInt32ToString( (UInt32) MaxTexCoordSets - 1 ) + ")";
            return false;
        }
        if ( withTangents && sets[ i ] == (UInt32) TangentSet )
        {
            problem = "the texture coordinate set " + CORE::UInt32ToString( (UInt32) TangentSet ) + " is the attribute of the tangent";
            return false;
        }
        for ( size_t j=0; j<i; ++j )
        {
            if ( sets[ j ] == sets[ i ] )
            {
                problem = "the texture coordinate set " + CORE::UInt32ToString( sets[ i ] ) + " is used twice";
                return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSkinningLayout::ToString( const TSetVector& sets )
{GUCEF_TRACE;

    CORE::CString text;
    for ( size_t i=0; i<sets.size(); ++i )
    {
        if ( i > 0 )
            text += ' ';
        text += CORE::UInt32ToString( sets[ i ] );
    }
    return text;
}

/*-------------------------------------------------------------------------*/

bool
CSkinningLayout::Parse( const CORE::CString& text, TSetVector& sets )
{GUCEF_TRACE;

    sets.clear();
    bool inNumber = false;
    UInt32 value = 0;
    for ( UInt32 i=0; i<=text.Length(); ++i )
    {
        const char c = i < text.Length() ? text[ i ] : ' ';
        if ( c >= '0' && c <= '9' )
        {
            value = value * 10 + (UInt32) ( c - '0' );
            inNumber = true;
            if ( value > 1000 )
            {
                sets.clear();
                return false;
            }
        }
        else
        if ( ' ' == c || ',' == c || '\t' == c )
        {
            if ( inNumber )
                sets.push_back( value );
            inNumber = false;
            value = 0;
        }
        else
        {
            sets.clear();
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
