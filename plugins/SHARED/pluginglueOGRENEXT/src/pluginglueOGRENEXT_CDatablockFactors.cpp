/*
 *  pluginglueOGRENEXT: The plain values of a material without a graph that can change while it is drawn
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

#include "OgreHlms.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsPbsDatablock.h"
#include "OgreHlmsUnlitDatablock.h"
#include "OgreRoot.h"

#ifndef GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#include "gucefSFX_CLevelSequenceDefinition.h"
#define GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#endif /* GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CDATABLOCKFACTORS_H
#include "pluginglueOGRENEXT_CDatablockFactors.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_CDATABLOCKFACTORS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CDATABLOCKFACTORS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef SFX::CLevelSequenceDefinition TDefinition;

const Float32 MinimumRoughness = 0.02f;     // a smoother surface has a highlight that overflows the half floats of the shader

/** The datablock of a name in the HLMS of a type, NULL when there is none */
Ogre::HlmsDatablock*
FindDatablock( Ogre::HlmsTypes type, const CORE::CString& material )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    Ogre::Hlms* hlms = GUCEF_NULL != root && GUCEF_NULL != root->getHlmsManager() ? root->getHlmsManager()->getHlms( type ) : GUCEF_NULL;
    return GUCEF_NULL != hlms ? hlms->getDatablock( Ogre::IdString( material.C_String() ) ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Ogre::HlmsPbsDatablock*
FindPbs( const CORE::CString& material )
{GUCEF_TRACE;

    return static_cast< Ogre::HlmsPbsDatablock* >( FindDatablock( Ogre::HLMS_PBS, material ) );
}

/*-------------------------------------------------------------------------*/

Ogre::HlmsUnlitDatablock*
FindUnlit( const CORE::CString& material )
{GUCEF_TRACE;

    return static_cast< Ogre::HlmsUnlitDatablock* >( FindDatablock( Ogre::HLMS_UNLIT, material ) );
}

/*-------------------------------------------------------------------------*/

void
Read( const Ogre::Vector3& colour, Float32 value[ 4 ] )
{GUCEF_TRACE;

    value[ 0 ] = colour.x;
    value[ 1 ] = colour.y;
    value[ 2 ] = colour.z;
    value[ 3 ] = 0.0f;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CDatablockFactors::GetValue( const CORE::CString& material, const CORE::CString& factor, Float32 value[ 4 ] )
{GUCEF_TRACE;

    const Ogre::HlmsPbsDatablock* pbs = FindPbs( material );
    if ( GUCEF_NULL == pbs )
    {
        const Ogre::HlmsUnlitDatablock* unlit = FindUnlit( material );
        if ( GUCEF_NULL == unlit || TDefinition::BaseColourFactor != factor )
            return false;
        const Ogre::ColourValue colour = unlit->hasColour() ? unlit->getColour() : Ogre::ColourValue::White;
        for ( UInt32 c=0; c<4; ++c )
            value[ c ] = colour[ c ];
        return true;
    }
    if ( TDefinition::BaseColourFactor == factor )
    {
        Read( pbs->getDiffuse(), value );
        value[ 3 ] = pbs->getTransparency();
        return true;
    }
    if ( TDefinition::EmissiveFactor == factor )
    {
        Read( pbs->getEmissive(), value );
        return true;
    }
    value[ 0 ] = value[ 1 ] = value[ 2 ] = value[ 3 ] = 0.0f;
    if ( TDefinition::RoughnessFactor == factor )
        value[ 0 ] = pbs->getRoughness();
    else
    if ( TDefinition::MetallicFactor == factor && Ogre::HlmsPbsDatablock::MetallicWorkflow == pbs->getWorkflow() )
        value[ 0 ] = pbs->getMetalness();
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDatablockFactors::SetValue( const CORE::CString& material, const CORE::CString& factor, const Float32 value[ 4 ] )
{GUCEF_TRACE;

    Float32 current[ 4 ];
    if ( !GetValue( material, factor, current ) )
        return false;
    Ogre::HlmsPbsDatablock* pbs = FindPbs( material );
    if ( GUCEF_NULL == pbs )
    {
        Ogre::HlmsUnlitDatablock* unlit = FindUnlit( material );
        if ( !unlit->hasColour() )
            unlit->setUseColour( true );
        unlit->setColour( Ogre::ColourValue( value[ 0 ], value[ 1 ], value[ 2 ], value[ 3 ] ) );
        return true;
    }
    const Ogre::Vector3 colour( value[ 0 ], value[ 1 ], value[ 2 ] );
    if ( TDefinition::BaseColourFactor == factor )
    {
        pbs->setDiffuse( colour );
        if ( Ogre::HlmsPbsDatablock::None != pbs->getTransparencyMode() && value[ 3 ] != current[ 3 ] )
            pbs->setTransparency( value[ 3 ], pbs->getTransparencyMode(), pbs->getUseAlphaFromTextures(), false );
    }
    else
    if ( TDefinition::EmissiveFactor == factor )
        pbs->setEmissive( colour );
    else
    if ( TDefinition::RoughnessFactor == factor )
        pbs->setRoughness( Ogre::Math::Clamp( value[ 0 ], MinimumRoughness, 1.0f ) );
    else
        pbs->setMetalness( Ogre::Math::Clamp( value[ 0 ], 0.0f, 1.0f ) );
    return true;
}


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
