/*
 *  pluginglueOGRE: the textures of the linearly transformed cosines table of the GGX BRDF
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

#include "OgreRoot.h"
#include "OgreTextureManager.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreResourceGroupManager.h"
#include "OgreException.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATERIAL_CLTCTABLE_H
#include "gucefMATERIAL_CLtcTable.h"
#define GUCEF_MATERIAL_CLTCTABLE_H
#endif /* GUCEF_MATERIAL_CLTCTABLE_H ? */

#include "pluginglueOGRE_CLtcTextures.h"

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

const char* const CLtcTextures::MatrixTextureName = "GucefLtcMatrix";
const char* const CLtcTextures::BrdfTextureName = "GucefLtcBrdf";
const char* const CLtcTextures::SphereTextureName = "GucefLtcSphere";

/*-------------------------------------------------------------------------*/

namespace {

void
MakeTexture( const char* name, UInt32 size, Ogre::PixelFormat format, GUCEF::vector< Float32 >& texels )
{GUCEF_TRACE;

    if ( Ogre::TextureManager::getSingleton().resourceExists( name, Ogre::RGN_INTERNAL ) )
        return;
    Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( name, Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D,
                                                                                  size, size, 0, format, Ogre::TU_DEFAULT );
    texture->getBuffer()->blitFromMemory( Ogre::PixelBox( size, size, 1, format, &texels[ 0 ] ) );
}

}

/*-------------------------------------------------------------------------*/

bool
CLtcTextures::Ensure( CORE::CString& problem )
{GUCEF_TRACE;

    if ( GUCEF_NULL == Ogre::Root::getSingletonPtr() || GUCEF_NULL == Ogre::Root::getSingleton().getRenderSystem() ||
         GUCEF_NULL == Ogre::TextureManager::getSingletonPtr() )
    {
        problem = "CLtcTextures::Ensure: there is no render system";
        return false;
    }
    try
    {
        if ( Ogre::TextureManager::getSingleton().resourceExists( MatrixTextureName, Ogre::RGN_INTERNAL ) &&
             Ogre::TextureManager::getSingleton().resourceExists( BrdfTextureName, Ogre::RGN_INTERNAL ) &&
             Ogre::TextureManager::getSingleton().resourceExists( SphereTextureName, Ogre::RGN_INTERNAL ) )
            return true;
        const MATERIAL::CLtcTable& table = MATERIAL::CLtcTable::GetShared();
        GUCEF::vector< Float32 > texels;
        table.GetMatrixTexels( texels );
        MakeTexture( MatrixTextureName, table.GetSize(), Ogre::PF_FLOAT32_RGBA, texels );
        table.GetBrdfTexels( texels );
        MakeTexture( BrdfTextureName, table.GetSize(), Ogre::PF_FLOAT32_RGBA, texels );
        table.GetSphereTexels( texels );
        MakeTexture( SphereTextureName, table.GetSphereSize(), Ogre::PF_FLOAT32_R, texels );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CLtcTextures::Ensure: " + CORE::CString( e.getFullDescription() );
    }
    return false;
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
