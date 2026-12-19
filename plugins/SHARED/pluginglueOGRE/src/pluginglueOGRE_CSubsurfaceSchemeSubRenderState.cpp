/*
 *  pluginglueOGRE: the run time shader system sub render state of the material scheme of the screen space subsurface pass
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

#include "OgrePass.h"
#include "OgreTechnique.h"
#include "OgreMaterial.h"
#include "OgreShaderFFPRenderState.h"
#include "OgreShaderRenderState.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CSUBSURFACESCHEMESUBRENDERSTATE_H
#include "pluginglueOGRE_CSubsurfaceSchemeSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CSUBSURFACESCHEMESUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSUBSURFACESCHEMESUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CPbrLightingSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#include "pluginglueOGRE_COgreRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRESHADERTECHNIQUERESOLVER_H
#include "pluginglueOGRE_COgreShaderTechniqueResolver.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRESHADERTECHNIQUERESOLVER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRESHADERTECHNIQUERESOLVER_H ? */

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

const Ogre::String&
CSubsurfaceSchemeSubRenderState::GetTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String typeName = "GucefSubsurfaceScheme";
    return typeName;
}

/*-------------------------------------------------------------------------*/

bool
CSubsurfaceSchemeSubRenderState::IsSubsurfaceScheme( const Ogre::String& schemeName )
{GUCEF_TRACE;

    COgreShaderTechniqueResolver* resolver = COgreGlobal::Instance()->GetRootSetup().GetShaderTechniqueResolver();
    if ( GUCEF_NULL == resolver )
        return false;
    COgreShaderTechniqueResolver::TStringVector types;
    resolver->GetSchemeSubRenderStates( schemeName, types );
    for ( size_t i=0; i<types.size(); ++i )
    {
        if ( GetTypeName() == types[ i ] )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CSubsurfaceSchemeSubRenderState::HiddenMaterialName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "GucefSubsurface/Hidden";
    return name;
}

/*-------------------------------------------------------------------------*/

void
CSubsurfaceSchemeSubRenderState::HidePass( Ogre::Pass& pass )
{GUCEF_TRACE;

    pass.setColourWriteEnabled( false );
    pass.setDepthWriteEnabled( false );
    pass.setDepthCheckEnabled( true );
    pass.setDepthFunction( Ogre::CMPF_ALWAYS_FAIL );
}

/*-------------------------------------------------------------------------*/

CSubsurfaceSchemeSubRenderState::CSubsurfaceSchemeSubRenderState( void )
    : Ogre::RTShader::SubRenderState()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CSubsurfaceSchemeSubRenderState::~CSubsurfaceSchemeSubRenderState()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CSubsurfaceSchemeSubRenderState::getType( void ) const
{GUCEF_TRACE;

    return GetTypeName();
}

/*-------------------------------------------------------------------------*/

int
CSubsurfaceSchemeSubRenderState::getExecutionOrder( void ) const
{GUCEF_TRACE;

    return Ogre::RTShader::FFP_PS_POST_PROCESS + 100;
}

/*-------------------------------------------------------------------------*/

void
CSubsurfaceSchemeSubRenderState::copyFrom( const Ogre::RTShader::SubRenderState& /*rhs*/ )
{GUCEF_TRACE;

    // no settings
}

/*-------------------------------------------------------------------------*/

bool
CSubsurfaceSchemeSubRenderState::preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass )
{GUCEF_TRACE;

    if ( GUCEF_NULL == renderState || GUCEF_NULL == dstPass )
        return false;
    if ( CPbrLightingSubRenderState::IsSplitSubsurface( *renderState ) )
    {
        // the pass as the material has it: a rebuild of a pass that was hidden before must show it again
        if ( GUCEF_NULL != srcPass )
        {
            dstPass->setColourWriteEnabled( srcPass->getColourWriteEnabled() );
            dstPass->setDepthWriteEnabled( srcPass->getDepthWriteEnabled() );
            dstPass->setDepthCheckEnabled( srcPass->getDepthCheckEnabled() );
            dstPass->setDepthFunction( srcPass->getDepthFunction() );
        }
        return true;
    }

    // not a surface that scatters: it only hides what is behind it, which the depth of the scene already does
    HidePass( *dstPass );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSubsurfaceSchemeSubRenderState::createCpuSubPrograms( Ogre::RTShader::ProgramSet* /*programSet*/ )
{GUCEF_TRACE;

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
