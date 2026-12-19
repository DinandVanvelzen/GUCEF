/*
 *  AssetWorkbenchStageOGRE: the material preview of the Ogre 1.x stage backend: a material of a script on a sphere, a cube or a plane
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

#include <Ogre.h>
#include <OgreShaderGenerator.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H
#include "gucefGUI_CPropertyRowDescriptor.h"
#define GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H
#endif /* GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#include "AssetWorkbenchStageOGRE_COgreWorkbenchStage.h"
#define ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CMATERIALVIEW_H
#include "AssetWorkbenchLib_CMaterialView.h"
#define ASSETWORKBENCHLIB_CMATERIALVIEW_H
#endif /* ASSETWORKBENCHLIB_CMATERIALVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CMESHINSPECTOR_H
#include "AssetWorkbenchLib_CMeshInspector.h"
#define ASSETWORKBENCHLIB_CMESHINSPECTOR_H
#endif /* ASSETWORKBENCHLIB_CMESHINSPECTOR_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMODEL_H
#include "AssetWorkbenchStageOGRE_COgreStageModel.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMODEL_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMODEL_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGERESOURCELOCATIONS_H
#include "AssetWorkbenchStageOGRE_COgreStageResourceLocations.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGERESOURCELOCATIONS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGERESOURCELOCATIONS_H ? */

#include "AssetWorkbenchStageOGRE_COgreStageMaterialPreview.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#include "pluginglueOGRE_COgreRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
ColourText( const Ogre::ColourValue& colour )
{
    return CORE::UInt32ToString( (UInt32) ( colour.r * 255.0f + 0.5f ) ) + "," + CORE::UInt32ToString( (UInt32) ( colour.g * 255.0f + 0.5f ) ) + "," +
           CORE::UInt32ToString( (UInt32) ( colour.b * 255.0f + 0.5f ) ) + "," + CORE::UInt32ToString( (UInt32) ( colour.a * 255.0f + 0.5f ) );
}

bool
ParseColour( const CORE::CString& text, Ogre::ColourValue& colour )
{
    GUI::CColour parsed;
    if ( !GUI::CColour::FromString( text, parsed ) )
        return false;
    colour = Ogre::ColourValue( (Float32) parsed.r / 255.0f, (Float32) parsed.g / 255.0f, (Float32) parsed.b / 255.0f, (Float32) parsed.a / 255.0f );
    return true;
}

const char* const CullingNames[] = { "None", "Clockwise", "Anticlockwise" };

const char*
PrimitiveName( EStagePrimitive primitive )
{
    switch ( primitive )
    {
        case STAGEPRIMITIVE_SPHERE: return "Sphere";
        case STAGEPRIMITIVE_CUBE:   return "Cube";
        default:                    return "Plane";
    }
}

}

static Ogre::Entity*
EntityOf( const CModelView& view )
{GUCEF_TRACE;

    COgreStageModel* model = COgreStageModel::From( const_cast< CIStageModel* >( &view.GetStageModel() ) );
    return GUCEF_NULL != model ? model->GetEntity() : GUCEF_NULL;
}


/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreStageMaterialPreview::COgreStageMaterialPreview( COgreWorkbenchStage& stage )
    : CIStageMaterialPreview()
    , m_stage( stage )
    , m_preview( stage )
    , m_materialNames()
    , m_selectedMaterial()
    , m_groupName()
    , m_fileGroup()
    , m_primitive( STAGEPRIMITIVE_SPHERE )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

}

/*-------------------------------------------------------------------------*/

COgreStageMaterialPreview::~COgreStageMaterialPreview()
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    Clear();
}

/*-------------------------------------------------------------------------*/

CModelView&
COgreStageMaterialPreview::GetModelView( void )
{GUCEF_TRACE;

    return m_preview;
}

/*-------------------------------------------------------------------------*/

void
COgreStageMaterialPreview::SetTransform( const MATH::CTTransform3D< Float32 >& transform )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    Ogre::Entity* entity = EntityOf( m_preview );
    if ( GUCEF_NULL == entity || GUCEF_NULL == entity->getParentSceneNode() )
        return;
    Ogre::SceneNode* node = entity->getParentSceneNode();
    node->setPosition( (Ogre::Real) transform.position.x, (Ogre::Real) transform.position.y, (Ogre::Real) transform.position.z );
    node->setOrientation( Ogre::Quaternion( (Ogre::Real) transform.rotation.w, (Ogre::Real) transform.rotation.x, (Ogre::Real) transform.rotation.y, (Ogre::Real) transform.rotation.z ) );
    node->setScale( (Ogre::Real) transform.scale.x, (Ogre::Real) transform.scale.y, (Ogre::Real) transform.scale.z );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreStageMaterialPreview::SetVisible( bool visible )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    Ogre::Entity* entity = EntityOf( m_preview );
    if ( GUCEF_NULL == entity )
        return;
    entity->setVisible( visible );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

bool
COgreStageMaterialPreview::GetWorldBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds ) const
{GUCEF_TRACE;

    bounds = GEOMETRY::CTAxisAlignedBox3D< Float32 >();
    Ogre::Entity* entity = EntityOf( m_preview );
    if ( GUCEF_NULL == entity || GUCEF_NULL == entity->getParentSceneNode() )
        return false;
    entity->getParentSceneNode()->_update( true, false );
    const Ogre::AxisAlignedBox& box = entity->getWorldBoundingBox( true );
    if ( !box.isFinite() )
        return false;
    bounds = GEOMETRY::CTAxisAlignedBox3D< Float32 >( MATH::CTPoint3D< Float32 >( box.getMinimum().x, box.getMinimum().y, box.getMinimum().z ),
                                                      MATH::CTPoint3D< Float32 >( box.getMaximum().x, box.getMaximum().y, box.getMaximum().z ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreStageMaterialPreview::DropFileGroup( void )
{GUCEF_TRACE;

    if ( !m_fileGroup.IsNULLOrEmpty() )
    {
        COgreStageResourceLocations::GetDefault().RemoveGroup( m_fileGroup );
        m_fileGroup.Clear();
    }
}

/*-------------------------------------------------------------------------*/

void
COgreStageMaterialPreview::Unshow( void )
{GUCEF_TRACE;

    m_preview.Unload();
    m_materialNames.clear();
    m_selectedMaterial.Clear();
}

/*-------------------------------------------------------------------------*/

void
COgreStageMaterialPreview::Clear( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    Unshow();
    DropFileGroup();
}

/*-------------------------------------------------------------------------*/

bool
COgreStageMaterialPreview::ShowFile( const CORE::CString& vfsPath, EStagePrimitive primitive )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    const CORE::CString path = vfsPath.ReplaceChar( '\\', '/' );
    const Int32 slash = path.HasChar( '/', false );
    if ( slash <= 0 || (UInt32) slash + 1 >= path.Length() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageMaterialPreview: The path " << vfsPath << " names no file in a folder" );
        return false;
    }
    const CORE::CString folder = path.SubstrToIndex( (UInt32) slash, true );
    const CORE::CString fileName = path.CutChars( (UInt32) slash + 1, true );

    Clear();
    COgreStageResourceLocations& locations = COgreStageResourceLocations::GetDefault();
    const CORE::CString group = "AssetWorkbench/MaterialFile" + CORE::PointerToString( this );
    locations.RemoveGroup( group );
    if ( !locations.AddLocation( group, folder, false ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageMaterialPreview: The folder " << folder << " cannot be a place of a resource group" );
        locations.RemoveGroup( group );
        return false;
    }
    m_fileGroup = group;
    CORE::CString::StringVector names;
    if ( !ShowScript( group, fileName, primitive, names ) )
    {
        DropFileGroup();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageMaterialPreview::ShowScript( const CORE::CString& groupName, const CORE::CString& scriptName, EStagePrimitive primitive, CORE::CString::StringVector& materialNames )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    Unshow();
    materialNames.clear();
    m_primitive = primitive;
    try
    {
        Ogre::DataStreamPtr stream = Ogre::ResourceGroupManager::getSingleton().openResource( scriptName.STL_String(), groupName.STL_String() );
        CORE::CString text = stream->getAsString();
        if ( scriptName.Lowercase().EndsWith( ".mtl" ) )
        {
            const Int32 slash = scriptName.HasChar( '/', false );
            const CORE::CString folder = slash >= 0 ? scriptName.SubstrToIndex( (UInt32) slash + 1, true ) : CORE::CString::Empty;
            CORE::CString::StringVector named;
            CMaterialView::ListWavefrontTextures( text, folder, named );
            CORE::CString::StringSet present;
            for ( size_t i=0; i<named.size(); ++i )
                if ( Ogre::ResourceGroupManager::getSingleton().resourceExists( groupName.STL_String(), named[ i ].STL_String() ) )
                    present.insert( named[ i ] );
            CORE::CString script;
            if ( !CMaterialView::TranslateWavefrontLibrary( text, scriptName, folder, &present, script ) )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreStageMaterialPreview: The library " << scriptName << " defines no material" );
                return false;
            }
            text = script;
            stream = Ogre::DataStreamPtr( OGRE_NEW Ogre::MemoryDataStream( ( scriptName + ".material" ).STL_String(), (void*) text.C_String(), text.ByteSize() - 1, false, true ) );
        }
        CMaterialView::ParseMaterialNames( text, m_materialNames );
        // a script that was read before is read again: the materials of it that are there are taken out, as Ogre refuses the same name twice
        for ( size_t i=0; i<m_materialNames.size(); ++i )
            if ( Ogre::MaterialManager::getSingleton().resourceExists( m_materialNames[ i ].STL_String(), groupName.STL_String() ) )
                Ogre::MaterialManager::getSingleton().remove( m_materialNames[ i ].STL_String(), groupName.STL_String() );
        stream->seek( 0 );
        Ogre::MaterialManager::getSingleton().parseScript( stream, groupName.STL_String() );
        m_groupName = groupName;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageMaterialPreview: The script " << scriptName << " cannot be read: " << e.getDescription() );
        materialNames = m_materialNames;
        return false;
    }
    materialNames = m_materialNames;
    if ( m_materialNames.empty() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreStageMaterialPreview: The script " << scriptName << " defines no material" );
        return false;
    }
    return Show( groupName, m_materialNames[ 0 ], primitive );
}

/*-------------------------------------------------------------------------*/

bool
COgreStageMaterialPreview::ShowShape( void )
{GUCEF_TRACE;

    const char* const names[ STAGEPRIMITIVE_COUNT ] = { Ogre::SceneManager::PT_SPHERE, Ogre::SceneManager::PT_CUBE, Ogre::SceneManager::PT_PLANE };
    if ( !m_preview.LoadMesh( Ogre::RGN_DEFAULT, names[ m_primitive ] ) )
        return false;
    if ( !m_selectedMaterial.IsNULLOrEmpty() )
        m_preview.SetSubMeshMaterial( 0, m_selectedMaterial, m_groupName );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageMaterialPreview::Show( const CORE::CString& groupName, const CORE::CString& materialName, EStagePrimitive primitive )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( (Int32) primitive < 0 || (Int32) primitive >= (Int32) STAGEPRIMITIVE_COUNT )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageMaterialPreview: There is no shape with the number " << (Int32) primitive );
        return false;
    }
    if ( !Ogre::MaterialManager::getSingleton().resourceExists( materialName.STL_String(), groupName.STL_String() ) &&
         !Ogre::MaterialManager::getSingleton().resourceExists( materialName.STL_String() ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageMaterialPreview: There is no material " << materialName );
        return false;
    }
    m_primitive = primitive;
    m_selectedMaterial = materialName;
    m_groupName = groupName;
    if ( m_materialNames.empty() )
        m_materialNames.push_back( materialName );
    return ShowShape();
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreStageMaterialPreview::GetAdjustmentKind( void ) const
{GUCEF_TRACE;

    return "ogre-material";
}

/*-------------------------------------------------------------------------*/

Ogre::MaterialPtr
COgreStageMaterialPreview::GetMaterial( void ) const
{GUCEF_TRACE;

    if ( m_selectedMaterial.IsNULLOrEmpty() )
        return Ogre::MaterialPtr();
    return Ogre::MaterialManager::getSingleton().getByName( m_selectedMaterial.STL_String(), m_groupName.STL_String() );
}

/*-------------------------------------------------------------------------*/

void
COgreStageMaterialPreview::WriteInspectorData( CORE::CDataNode& root ) const
{GUCEF_TRACE;

    root.SetName( "Material" );
    root.SetAttribute( "Name", m_selectedMaterial );
    Ogre::MaterialPtr material = GetMaterial();
    if ( !material )
        return;

    CORE::CDataNode* general = root.AddChild( "General" );
    general->SetAttribute( "Group", CORE::CString( material->getGroup() ) );
    general->SetAttribute( "Techniques", CORE::UInt32ToString( material->getNumTechniques() ) );
    general->SetAttribute( "Shape", PrimitiveName( m_primitive ) );
    if ( material->getNumTechniques() > 0 )
        general->SetAttribute( "Passes", CORE::UInt32ToString( material->getTechnique( 0 )->getNumPasses() ) );
    if ( m_materialNames.size() > 1 )
    {
        CORE::CString all;
        for ( size_t i=0; i<m_materialNames.size(); ++i )
            all += ( 0 == i ? "" : ", " ) + m_materialNames[ i ];
        general->SetAttribute( "InScript", all );
    }

    if ( 0 == material->getNumTechniques() || 0 == material->getTechnique( 0 )->getNumPasses() )
        return;
    Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
    CORE::CDataNode* parameters = root.AddChild( "Pass" );
    parameters->SetAttribute( "Lighting", pass->getLightingEnabled() ? "true" : "false" );
    parameters->SetAttribute( "Ambient", ColourText( pass->getAmbient() ) );
    parameters->SetAttribute( "Diffuse", ColourText( pass->getDiffuse() ) );
    parameters->SetAttribute( "Specular", ColourText( pass->getSpecular() ) );
    parameters->SetAttribute( "Emissive", ColourText( pass->getSelfIllumination() ) );
    parameters->SetAttribute( "Shininess", GUI::CPropertyRowDescriptor::NumberToText( pass->getShininess(), 1 ) );
    parameters->SetAttribute( "DepthWrite", pass->getDepthWriteEnabled() ? "true" : "false" );
    parameters->SetAttribute( "DepthCheck", pass->getDepthCheckEnabled() ? "yes" : "no" );
    const UInt32 culling = (UInt32) pass->getCullingMode() > 0 ? (UInt32) pass->getCullingMode() - 1 : 0;
    parameters->SetAttribute( "Culling", CullingNames[ culling < 3 ? culling : 0 ] );
    parameters->SetAttribute( "Programs", pass->hasGpuProgram( Ogre::GPT_VERTEX_PROGRAM ) || pass->hasGpuProgram( Ogre::GPT_FRAGMENT_PROGRAM ) ? "yes" : "generated" );

    CORE::CDataNode* textures = root.AddChild( "Textures" );
    for ( unsigned short u=0; u<pass->getNumTextureUnitStates(); ++u )
    {
        Ogre::TextureUnitState* unit = pass->getTextureUnitState( u );
        CORE::CDataNode* slot = textures->AddChild( "Slot" + CORE::UInt32ToString( u ) );
        const CORE::CString textureName = unit->getNumFrames() > 0 ? CORE::CString( unit->getFrameTextureName( 0 ) ) : CORE::CString::Empty;
        slot->SetAttribute( "Texture", textureName );
        if ( !textureName.IsNULLOrEmpty() )
        {
            Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().getByName( textureName.STL_String(), material->getGroup() );
            if ( texture && texture->isLoaded() )
            {
                slot->SetAttribute( "Size", CORE::UInt32ToString( texture->getWidth() ) + " x " + CORE::UInt32ToString( texture->getHeight() ) );
                slot->SetAttribute( "Format", CORE::CString( Ogre::PixelUtil::getFormatName( texture->getFormat() ) ) );
                slot->SetAttribute( "Memory", CMeshInspector::FormatByteCount( texture->getSize() ) );
            }
            else
                slot->SetAttribute( "Size", "not loaded" );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
COgreStageMaterialPreview::GetInspectorDescriptors( GUI::CPropertyInspectorForm::TDescriptorMap& descriptors ) const
{GUCEF_TRACE;

    descriptors.clear();
    CORE::CString::StringVector culling;
    for ( UInt32 i=0; i<3; ++i )
        culling.push_back( CullingNames[ i ] );
    descriptors[ "Pass@Lighting" ] = GUI::CPropertyRowDescriptor::Boolean();
    descriptors[ "Pass@Ambient" ] = GUI::CPropertyRowDescriptor::Colour();
    descriptors[ "Pass@Diffuse" ] = GUI::CPropertyRowDescriptor::Colour();
    descriptors[ "Pass@Specular" ] = GUI::CPropertyRowDescriptor::Colour();
    descriptors[ "Pass@Emissive" ] = GUI::CPropertyRowDescriptor::Colour();
    descriptors[ "Pass@Shininess" ] = GUI::CPropertyRowDescriptor::NumberInRange( 0.0, 128.0, 1 );
    descriptors[ "Pass@DepthWrite" ] = GUI::CPropertyRowDescriptor::Boolean();
    descriptors[ "Pass@Culling" ] = GUI::CPropertyRowDescriptor::Choice( culling );
}

/*-------------------------------------------------------------------------*/

bool
COgreStageMaterialPreview::ApplyProperty( const CORE::CString& path, const CORE::CString& value )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    Ogre::MaterialPtr material = GetMaterial();
    if ( !material || 0 == material->getNumTechniques() || 0 == material->getTechnique( 0 )->getNumPasses() )
        return false;
    Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
    Ogre::ColourValue colour;
    bool applied = true;
    if ( "Pass@Lighting" == path )
        pass->setLightingEnabled( CORE::StringToBool( value, true ) );
    else
    if ( "Pass@Ambient" == path && ParseColour( value, colour ) )
        pass->setAmbient( colour );
    else
    if ( "Pass@Diffuse" == path && ParseColour( value, colour ) )
        pass->setDiffuse( colour );
    else
    if ( "Pass@Specular" == path && ParseColour( value, colour ) )
        pass->setSpecular( colour );
    else
    if ( "Pass@Emissive" == path && ParseColour( value, colour ) )
        pass->setSelfIllumination( colour );
    else
    if ( "Pass@Shininess" == path )
        pass->setShininess( CORE::StringToFloat( value, 0.0f ) );
    else
    if ( "Pass@DepthWrite" == path )
        pass->setDepthWriteEnabled( CORE::StringToBool( value, true ) );
    else
    if ( "Pass@Culling" == path )
    {
        Ogre::CullingMode mode = Ogre::CULL_NONE;
        if ( "Clockwise" == value )
            mode = Ogre::CULL_CLOCKWISE;
        else
        if ( "Anticlockwise" == value )
            mode = Ogre::CULL_ANTICLOCKWISE;
        pass->setCullingMode( mode );
    }
    else
        applied = false;

    if ( applied )
    {
        // the generated shaders have the old values until the generator is told to make them again
        if ( GUCEF_NULL != Ogre::RTShader::ShaderGenerator::getSingletonPtr() )
            Ogre::RTShader::ShaderGenerator::getSingleton().invalidateMaterial( Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME, *material );
        m_stage.MarkDirty();
    }
    return applied;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
