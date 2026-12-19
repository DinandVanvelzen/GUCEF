/*
 *  AssetWorkbenchStageOGRENEXT: the datablocks of the workbench on OgreNext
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

#include <OgreRoot.h>
#include <OgreException.h>
#include <OgreHlmsManager.h>
#include <OgreHlms.h>
#include <OgreHlmsDatablock.h>
#include <OgreHlmsUnlitDatablock.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATH_COLOURFUNCTIONS_H
#include "gucefMATH_ColourFunctions.h"
#define GUCEF_MATH_COLOURFUNCTIONS_H
#endif /* GUCEF_MATH_COLOURFUNCTIONS_H ? */

#include "AssetWorkbenchStageOGRENEXT_COgreNextWorkbenchDatablocks.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString COgreNextWorkbenchDatablocks::HiddenDatablockName = "AssetWorkbench/Hidden";
const CORE::CString COgreNextWorkbenchDatablocks::VertexColourDatablockName = "AssetWorkbench/VertexColour";

/*-------------------------------------------------------------------------*/

Ogre::ColourValue
COgreNextWorkbenchDatablocks::FromDisplay( Float32 red, Float32 green, Float32 blue, Float32 alpha )
{GUCEF_TRACE;

    return Ogre::ColourValue( MATH::SrgbToLinear( red ), MATH::SrgbToLinear( green ), MATH::SrgbToLinear( blue ), alpha );
}

/*-------------------------------------------------------------------------*/

Ogre::HlmsDatablock*
COgreNextWorkbenchDatablocks::GetDefaultPbs( void )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root || GUCEF_NULL == root->getHlmsManager() )
        return GUCEF_NULL;
    Ogre::Hlms* pbs = root->getHlmsManager()->getHlms( Ogre::HLMS_PBS );
    return GUCEF_NULL != pbs ? pbs->getDefaultDatablock() : root->getHlmsManager()->getDefaultDatablock();
}

/*-------------------------------------------------------------------------*/

Ogre::HlmsDatablock*
COgreNextWorkbenchDatablocks::Find( const CORE::CString& name )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root || GUCEF_NULL == root->getHlmsManager() || name.IsNULLOrEmpty() )
        return GUCEF_NULL;
    return root->getHlmsManager()->getDatablockNoDefault( Ogre::IdString( name.STL_String() ) );
}

/*-------------------------------------------------------------------------*/

Ogre::HlmsDatablock*
COgreNextWorkbenchDatablocks::EnsureHidden( void )
{GUCEF_TRACE;

    Ogre::HlmsDatablock* existing = Find( HiddenDatablockName );
    if ( GUCEF_NULL != existing )
        return existing;
    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root || GUCEF_NULL == root->getHlmsManager() )
        return GUCEF_NULL;
    Ogre::Hlms* unlit = root->getHlmsManager()->getHlms( Ogre::HLMS_UNLIT );
    if ( GUCEF_NULL == unlit )
        return GUCEF_NULL;
    try
    {
        // a blend that adds zero to the target, and no depth: the sub meshes it is set on leave the picture as it is
        Ogre::HlmsMacroblock macroblock;
        macroblock.mDepthCheck = false;
        macroblock.mDepthWrite = false;
        macroblock.mCullMode = Ogre::CULL_NONE;
        Ogre::HlmsBlendblock blendblock;
        blendblock.mIsTransparent = 1;
        blendblock.mSourceBlendFactor = Ogre::SBF_ZERO;
        blendblock.mDestBlendFactor = Ogre::SBF_ONE;
        blendblock.mSourceBlendFactorAlpha = Ogre::SBF_ZERO;
        blendblock.mDestBlendFactorAlpha = Ogre::SBF_ONE;
        return unlit->createDatablock( Ogre::IdString( HiddenDatablockName.STL_String() ), HiddenDatablockName.STL_String(), macroblock, blendblock, Ogre::HlmsParamVec() );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchDatablocks: The datablock of a hidden sub mesh cannot be made: " << e.getDescription() );
        return GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

Ogre::HlmsDatablock*
COgreNextWorkbenchDatablocks::EnsureVertexColour( void )
{GUCEF_TRACE;

    Ogre::HlmsDatablock* existing = Find( VertexColourDatablockName );
    if ( GUCEF_NULL != existing )
        return existing;
    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root || GUCEF_NULL == root->getHlmsManager() )
        return GUCEF_NULL;
    Ogre::Hlms* unlit = root->getHlmsManager()->getHlms( Ogre::HLMS_UNLIT );
    if ( GUCEF_NULL == unlit )
        return GUCEF_NULL;
    try
    {
        Ogre::HlmsMacroblock macroblock;
        Ogre::HlmsBlendblock blendblock;
        Ogre::HlmsDatablock* datablock = unlit->createDatablock( Ogre::IdString( VertexColourDatablockName.STL_String() ), VertexColourDatablockName.STL_String(),
                                                                 macroblock, blendblock, Ogre::HlmsParamVec() );
        Ogre::HlmsUnlitDatablock* unlitDatablock = dynamic_cast< Ogre::HlmsUnlitDatablock* >( datablock );
        if ( GUCEF_NULL != unlitDatablock )
            unlitDatablock->setUseColour( true );
        return datablock;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchDatablocks: The datablock of the vertex colours cannot be made: " << e.getDescription() );
        return GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

Ogre::HlmsDatablock*
COgreNextWorkbenchDatablocks::MakeWireframeCopy( const Ogre::HlmsDatablock& source, const CORE::CString& name )
{GUCEF_TRACE;

    if ( GUCEF_NULL != Find( name ) )
        return GUCEF_NULL;
    try
    {
        Ogre::HlmsDatablock* copy = source.clone( name.STL_String() );
        if ( GUCEF_NULL == copy )
            return GUCEF_NULL;
        Ogre::HlmsMacroblock macroblock( *copy->getMacroblock() );
        macroblock.mPolygonMode = Ogre::PM_WIREFRAME;
        copy->setMacroblock( macroblock );
        return copy;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchDatablocks: The wireframe copy " << name << " cannot be made: " << e.getDescription() );
        return GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchDatablocks::Destroy( const CORE::CString& name )
{GUCEF_TRACE;

    Ogre::HlmsDatablock* datablock = Find( name );
    if ( GUCEF_NULL == datablock )
        return;
    try
    {
        datablock->getCreator()->destroyDatablock( Ogre::IdString( name.STL_String() ) );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchDatablocks: The datablock " << name << " cannot be removed: " << e.getDescription() );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
