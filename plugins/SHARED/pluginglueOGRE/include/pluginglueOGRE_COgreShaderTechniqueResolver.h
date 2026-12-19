/*
 *  pluginglueOGRE: Support library of the Ogre 1.x plugin set: Ogre Root setup, log, plugin loading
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

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRESHADERTECHNIQUERESOLVER_H
#define GUCEF_PLUGINGLUE_OGRE_COGRESHADERTECHNIQUERESOLVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreMaterialManager.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace Ogre { namespace RTShader { class ShaderGenerator; } }

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Gives materials a technique of the run time shader system when a viewport asks for a material scheme that the
 *  material has no technique for and the shader generator knows that scheme.
 *
 *  The render systems without a fixed function pipeline (OpenGL 3+, OpenGL ES 2, Vulkan, Direct3D 11) render their
 *  viewports in the scheme of the shader generator. A material of a file or of the application has techniques of
 *  the default scheme only; when a renderable with it is drawn, the material manager asks its listeners for a
 *  technique of the viewport's scheme, and this resolver makes one with generated shaders from the default
 *  technique. The illumination passes of such techniques (stencil shadows) are kept in step with the generator.
 *
 *  It does what OgreBites::SGTechniqueResolverListener of Ogre's application framework does, which GUCEF does not
 *  build. COgreRootSetup installs it when it starts the shader generator.
 *
 *  A scheme can have sub render states that every material drawn in it gets on each pass (SetSchemeSubRenderStates()):
 *  the scene look (CSceneLook) gives its scheme the exposure and the height fog that way. Materials of the resource
 *  groups registered with AddUnexposedResourceGroup() do not get them (helper materials: grids, gizmos, overlays); the
 *  internal resource group of Ogre is one of those from the start. The sub render states are added to the render state of
 *  each pass of the material in the scheme, so a material keeps them when the shader generator rebuilds its programs;
 *  changing the list or the groups updates the materials that have a technique of the scheme already.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP COgreShaderTechniqueResolver : public Ogre::MaterialManager::Listener
{
    public:

    explicit COgreShaderTechniqueResolver( Ogre::RTShader::ShaderGenerator& shaderGenerator );

    virtual ~COgreShaderTechniqueResolver();

    /** A technique of the scheme with generated shaders, NULL when the scheme is not one of the shader generator */
    virtual Ogre::Technique* handleSchemeNotFound( unsigned short schemeIndex         ,
                                                   const Ogre::String& schemeName     ,
                                                   Ogre::Material* originalMaterial   ,
                                                   unsigned short lodIndex            ,
                                                   const Ogre::Renderable* renderable ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool afterIlluminationPassesCreated( Ogre::Technique* technique ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool beforeIlluminationPassesCleared( Ogre::Technique* technique ) GUCEF_VIRTUAL_OVERRIDE;

    /** How many techniques this resolver made: for tests */
    UInt32 GetTechniquesCreated( void ) const;

    typedef GUCEF::vector< Ogre::String > TStringVector;

    /**
     *  Every material drawn in the scheme 'schemeName' gets the sub render states of the types 'subRenderStateTypes' on
     *  each of its passes, unless its resource group is unexposed. Replaces an earlier list of the scheme; materials that
     *  have a technique of the scheme already are updated. The scheme has to exist in the shader generator.
     */
    void SetSchemeSubRenderStates( const Ogre::String& schemeName, const TStringVector& subRenderStateTypes );

    /** Takes the sub render states of SetSchemeSubRenderStates() out of the materials of the scheme again */
    void ClearSchemeSubRenderStates( const Ogre::String& schemeName );

    /** Whether the scheme has sub render states of SetSchemeSubRenderStates() */
    bool HasSchemeSubRenderStates( const Ogre::String& schemeName ) const;

    /** The schemes that have sub render states of SetSchemeSubRenderStates() */
    void GetSchemesWithSubRenderStates( TStringVector& schemeNames ) const;

    /** The sub render state types of SetSchemeSubRenderStates() of the scheme; empty when it has none */
    void GetSchemeSubRenderStates( const Ogre::String& schemeName, TStringVector& subRenderStateTypes ) const;

    /** The materials of 'groupName' do not get the sub render states of the schemes, from now on and those drawn already */
    void AddUnexposedResourceGroup( const Ogre::String& groupName );

    /** The materials of 'groupName' get the sub render states of the schemes again */
    void RemoveUnexposedResourceGroup( const Ogre::String& groupName );

    bool IsUnexposedResourceGroup( const Ogre::String& groupName ) const;

    private:

    typedef GUCEF::set< Ogre::String > TNameSet;
    typedef GUCEF::map< Ogre::String, TNameSet > TGroupMaterialsMap;
    typedef GUCEF::map< Ogre::String, TGroupMaterialsMap > TSchemeMaterialsMap;
    typedef GUCEF::map< Ogre::String, TStringVector > TSchemeSubRenderStatesMap;

    /** Adds or removes the sub render states 'types' on the passes of a material in a scheme; 'invalidate' makes the generator rebuild its programs */
    void ApplySubRenderStates( const Ogre::String& schemeName, const Ogre::String& materialName, const Ogre::String& groupName,
                               const TStringVector& types, bool add, bool invalidate );

    /** Applies the list of a scheme to all materials of a scheme that have a technique of it */
    void ApplyToScheme( const Ogre::String& schemeName, const TStringVector& types, bool add );

    /** Applies the lists of every scheme to the materials of one group */
    void ApplyToGroup( const Ogre::String& groupName, bool add );

    COgreShaderTechniqueResolver( const COgreShaderTechniqueResolver& src );              /**< not implemented */
    COgreShaderTechniqueResolver& operator=( const COgreShaderTechniqueResolver& src );   /**< not implemented */

    private:

    Ogre::RTShader::ShaderGenerator& m_shaderGenerator;
    UInt32 m_techniquesCreated;
    TSchemeSubRenderStatesMap m_schemeSubRenderStates;
    TNameSet m_unexposedGroups;
    TSchemeMaterialsMap m_schemeMaterials;      /**< the materials this resolver made a technique for, per scheme and group */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_COGRESHADERTECHNIQUERESOLVER_H ? */
