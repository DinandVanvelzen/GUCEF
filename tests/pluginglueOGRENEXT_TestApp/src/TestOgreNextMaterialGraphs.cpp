/*
 *  pluginglueOGRENEXT_TestApp: Test application for the OgreNext glue modules (pluginglueOGRENEXT)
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

#include <OgreBillboard.h>
#include <OgreBillboardSet.h>
#include <OgreCamera.h>
#include <OgreDataStream.h>
#include <OgreException.h>
#include <OgreHlmsJson.h>
#include <OgreHlmsManager.h>
#include <OgreHlmsPbsDatablock.h>
#include <OgreHlmsUnlitDatablock.h>
#include <OgreImage2.h>
#include <OgreItem.h>
#include <OgreManualObject2.h>
#include <OgreRenderSystem.h>
#include <OgreResourceGroupManager.h>
#include <OgreRoot.h>
#include <OgreScriptCompiler.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreTextureBox.h>
#include <OgreTextureGpuManager.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#include "gucefMATERIAL_CMaterialGraphEvaluator.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHINTRINSICS_H
#include "gucefMATERIAL_CMaterialGraphIntrinsics.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHINTRINSICS_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHINTRINSICS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H
#include "pluginglueOGRE_CLevelSequencePlayer.h"
#define GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CGRAPHMATERIALBINDING_H
#include "pluginglueOGRENEXT_CGraphMaterialBinding.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_CGRAPHMATERIALBINDING_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CGRAPHMATERIALBINDING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H
#include "pluginglueOGRENEXT_COgreNextGraphMaterials.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHPASSDATA_H
#include "pluginglueOGRENEXT_COgreNextGraphPassData.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHPASSDATA_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHPASSDATA_H ? */

#include "TestOgreNextAllocationCounter.h"
#include "TestOgreNextEffects.h"
#include "TestOgreNextSupport.h"
#include "TestOgreNextMaterialScene.h"
#include "TestOgreNextGraphSupport.h"
#include "TestOgreNextMaterialGraphs.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GRAPHTEST;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef MATERIAL::CMaterialGraphEvaluator                   TEvaluator;
typedef PLUGINGLUE::OGRENEXT::CMaterialGraphPieceWriter     TWriter;
typedef PLUGINGLUE::OGRENEXT::COgreNextMaterialExtension    TExtension;
typedef PLUGINGLUE::OGRENEXT::COgreNextObjectData           TObjectData;
typedef PLUGINGLUE::OGRENEXT::COgreNextObjectDataBuffer     TObjectDataBuffer;
typedef GUCEF::vector< Int32 >                              TIds;

/*-------------------------------------------------------------------------*/

/** The texture 'Known' has the colour of KnownColour everywhere and 4 x 4 texels */
const Float32 KnownColour[ 4 ] = { 64.0f / 255.0f, 128.0f / 255.0f, 192.0f / 255.0f, 1.0f };

class CGraphTestSampler : public TEvaluator::CITextureSampler
{
    public:

    virtual bool Sample( const CORE::CString& texture, const Float32*, UInt32, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        for ( UInt32 c=0; c<4; ++c )
            rgba[ c ] = KnownColour[ c ];
        return "Known" == texture;
    }

    virtual bool GetSize( const CORE::CString&, UInt32 size[ 3 ] ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        size[ 0 ] = size[ 1 ] = 4;
        size[ 2 ] = 1;
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** A parameter with values that are in the domain of every op */
Int32
Parameter( TGraph& graph, UInt32 index, UInt32 width )
{GUCEF_TRACE;

    static const Float32 values[ 6 ][ 4 ] = { { 0.35f, 0.62f, 0.18f, 0.8f }, { 0.55f, 0.27f, 0.91f, 0.4f }, { 0.75f, 0.45f, 0.6f, 0.3f }, { 1.5f, 1.25f, 1.75f, 2.0f }, { 2.5f, 2.25f, 2.75f, 3.0f }, { 0.2f, 0.3f, 0.4f, 0.5f } };
    const CORE::CString name = "P" + CORE::ToString( index );
    graph.AddParameter( name, width > 1 ? "float" + CORE::ToString( width ) : CORE::CString( "float" ), values[ index % 6 ], width );
    return graph.AddParameterNode( name );
}

/** The op with parameters as operands, with the widest operands that it takes; -1 when it takes none */
Int32
AddWithParameters( TGraph& graph, Int32 op )
{GUCEF_TRACE;

    CORE::CDataNode attributes;
    if ( TGraph::OP_SWIZZLE == op )
        attributes.SetAttribute( "mask", "yx1" );
    if ( TGraph::OP_COLOURSPACE == op )
    {
        attributes.SetAttribute( "from", "rgb" );
        attributes.SetAttribute( "to", "hsv" );
    }
    if ( TGraph::OP_UNITYSIMPLENOISE == op )
        attributes.SetAttribute( "hash", "deterministic" );     // the other one takes the fraction of 43758 sines, which depends on the sine of the GPU
    const CORE::CString name = TGraph::GetOpName( op );
    if ( TGraph::OP_SPEEDTREEWIND == op )
    {
        // with all of its blocks
        TIds in;
        in.push_back( Parameter( graph, 0, 3 ) ); in.push_back( Parameter( graph, 1, 3 ) ); in.push_back( Parameter( graph, 2, 4 ) ); in.push_back( Parameter( graph, 3, 1 ) );
        for ( UInt32 i=0; i<(UInt32) MATERIAL::CMaterialGraphIntrinsics::MaxTreeWindBlocks; ++i )
            in.push_back( Parameter( graph, 4 + i, 4 ) );
        return graph.AddNode( name, in, 3 );
    }
    for ( UInt32 count=1; count<=5; ++count )
    {
        const UInt32 combinations = 1u << ( 2 * count );
        for ( UInt32 c=0; c<combinations; ++c )
        {
            GUCEF::vector< UInt32 > widths;
            UInt32 rest = combinations - 1 - c;
            for ( UInt32 i=0; i<count; ++i, rest /= 4 )
                widths.push_back( 1 + rest % 4 );
            const UInt32 width = TGraph::WidthOf( name, widths, attributes );
            if ( 0 == width )
                continue;
            TIds in;
            for ( UInt32 i=0; i<count; ++i )
                in.push_back( Parameter( graph, i, widths[ i ] ) );
            return graph.AddNode( name, in, width, &attributes );
        }
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

/** A value of a graph that is shown as an unlit colour and compared with the value of the evaluator */
class CGraphValue
{
    public:

    /** 'graph' becomes an unlit material that shows up to three components of the node from 0 to 1 */
    CGraphValue( const TGraph& source, Int32 node, const TEvaluator::SContext& context )
        : graph( source )
        , isFinite( true )
        , m_scale( 1.0f )
    {GUCEF_TRACE;

        CGraphTestSampler sampler;
        graph.outputs[ "value" ] = node;
        TEvaluator evaluator( graph, sampler );
        UInt32 width = 0;
        Float32 value[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        isFinite = evaluator.Evaluate( "value", context, value, width );
        graph.outputs.erase( "value" );
        Float32 largest = 0.0f;
        for ( UInt32 c=0; c<3; ++c )
        {
            m_value[ c ] = c < width ? value[ c ] : 0.0f;
            isFinite = isFinite && m_value[ c ] - m_value[ c ] == 0.0f;
            const Float32 size = m_value[ c ] < 0.0f ? -m_value[ c ] : m_value[ c ];
            largest = size > largest ? size : largest;
        }
        m_scale = largest > 1e-6f ? 0.45f / largest : 1.0f;
        const char* const masks[ 4 ] = { "x00", "xy0", "xyz", "xyz" };
        const Int32 scaled = Op( graph, "mul", Swizzle( graph, node, masks[ width > 0 && width < 4 ? width - 1 : 3 ] ), Constant( graph, m_scale ) );
        graph.outputs[ "emissive" ] = Op( graph, "add", scaled, Constant( graph, 0.5f ) );
        graph.shadingModel = "unlit";
    }

    bool IsShown( const CMaterialTestScene& scene, Ogre::Real x, Ogre::Real y, const char* what ) const
    {GUCEF_TRACE;

        Int32 expected[ 3 ];
        GetExpected( expected );
        if ( scene.Is( x, y, expected[ 0 ], expected[ 1 ], expected[ 2 ], 2 ) )
            return true;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Material graph tests: " << what << " is not the value of the evaluator: " << m_value[ 0 ] << "," << m_value[ 1 ] << "," << m_value[ 2 ] );
        return false;
    }

    /** The bytes of the colour that shows the value */
    CORE::CString GetExpectedText( void ) const
    {GUCEF_TRACE;

        Int32 expected[ 3 ];
        GetExpected( expected );
        return CORE::ToString( expected[ 0 ] ) + "," + CORE::ToString( expected[ 1 ] ) + "," + CORE::ToString( expected[ 2 ] );
    }

    TGraph graph;
    bool isFinite;

    private:

    void GetExpected( Int32 expected[ 3 ] ) const
    {GUCEF_TRACE;

        for ( UInt32 c=0; c<3; ++c )
            expected[ c ] = (Int32) ( 255.0f * ( m_value[ c ] * m_scale + 0.5f ) + 0.5f );
    }

    Float32 m_value[ 3 ];
    Float32 m_scale;
};

/*-------------------------------------------------------------------------*/

void
ReportException( const char* renderer, const Ogre::Exception& e )
{GUCEF_TRACE;

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Material graph tests on " << renderer << ": " << e.getFullDescription().c_str() );
}

/*-------------------------------------------------------------------------*/

#define END_OF_RENDERER_TESTCASE    \
        catch ( const Ogre::Exception& e )      \
        {                                       \
            ReportException( renderer, e );     \
            ERRORHERE;                          \
        }                                       \
        catch ( ... )                           \
        {                                       \
            ERRORHERE;                          \
        }                                       \
    GUCEF_TESTFW_TESTCASE_END

/*-------------------------------------------------------------------------*/

void
TestOps( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material graphs: every op without scene inputs has the value of the evaluator in the pixel shader" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CGraphTestMaterials materials( *hlms );
            CMaterialTestScene scene( false );
            GUCEF::vector< CGraphValue > values;
            GUCEF::vector< Int32 > ops;
            for ( Int32 op=0; op<TGraph::OP_COUNT; ++op )
            {
                if ( !MATERIAL::CMaterialGraphStagePlan::IsFoldable( op ) || TGraph::OP_TRANSFORM == op )
                    continue;
                TGraph graph;
                const Int32 node = AddWithParameters( graph, op );
                ASSERT_TRUE( node >= 0 );
                const CGraphValue value( graph, node, TEvaluator::SContext() );
                ASSERT_TRUE( value.isFinite );
                ASSERT_TRUE( GUCEF_NULL != materials.Add( value.graph ) );
                const size_t i = values.size();
                scene.AddItem( materials.GetName(), Ogre::Vector3( -2.25f + 0.5f * (Ogre::Real) ( i % 10 ), -2.25f + 0.5f * (Ogre::Real) ( i / 10 ), 0.0f ), 0.4f );
                values.push_back( value );
                ops.push_back( op );
            }
            ASSERT_TRUE( values.size() > 50 && values.size() <= 100 );
            scene.Draw();
            UInt32 wrong = 0;
            for ( size_t i=0; i<values.size(); ++i )
            {
                // beside the middle: there the edge between the two triangles splits the group of pixels that a derivative is taken
                // from, and the software rasteriser of Mesa may read a buffer as zero for the pixels outside of a triangle
                const Ogre::Real x = -2.15f + 0.5f * (Ogre::Real) ( i % 10 );
                const Ogre::Real y = -2.25f + 0.5f * (Ogre::Real) ( i / 10 );
                if ( values[ i ].IsShown( scene, x, y, TGraph::GetOpName( ops[ i ] ) ) )
                    continue;
                ++wrong;
                const CORE::CString failure = CORE::CString( "The pixel shader does not show the value of the evaluator for the op " ) + TGraph::GetOpName( ops[ i ] ) + ": " + values[ i ].GetExpectedText() +
                    " expected, " + CORE::ToString( scene.Byte( x, y, 0 ) ) + "," + CORE::ToString( scene.Byte( x, y, 1 ) ) + "," + CORE::ToString( scene.Byte( x, y, 2 ) ) + " shown";
                TESTFW::CTestContext::Instance().RecordFailure( failure.C_String(), __FILE__, __LINE__ );
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Material graph tests on " << renderer << ": " << (UInt32) values.size() << " ops, " << wrong << " differ from the evaluator" );
            ASSERT_TRUE( 0 == wrong );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

/** A scene input, or a transformation of one, as a node of a graph */
Int32
AddInput( TGraph& graph, UInt32 index, const char*& what )
{GUCEF_TRACE;

    // op, attribute, value: a table set up with aggregate initialisation
    static const char* const inputs[][ 3 ] =
    {
        { "worldPosition", GUCEF_NULL, GUCEF_NULL }, { "worldPosition", "kind", "noOffsets" }, { "worldPosition", "kind", "cameraRelative" },
        { "objectPosition", GUCEF_NULL, GUCEF_NULL }, { "objectOrientation", GUCEF_NULL, GUCEF_NULL },
        { "cameraPosition", GUCEF_NULL, GUCEF_NULL }, { "cameraVector", GUCEF_NULL, GUCEF_NULL },
        { "vertexNormalWS", GUCEF_NULL, GUCEF_NULL }, { "vertexTangentWS", GUCEF_NULL, GUCEF_NULL }, { "pixelNormalWS", GUCEF_NULL, GUCEF_NULL }, { "reflectionVectorWS", GUCEF_NULL, GUCEF_NULL },
        { "screenPosition", GUCEF_NULL, GUCEF_NULL }, { "screenPosition", "kind", "pixel" }, { "pixelDepth", GUCEF_NULL, GUCEF_NULL }, { "twoSidedSign", GUCEF_NULL, GUCEF_NULL },
        { "time", GUCEF_NULL, GUCEF_NULL }, { "time", "kind", "game" }, { "time", "kind", "delta" },
        { "perInstanceRandom", GUCEF_NULL, GUCEF_NULL }, { "perInstanceFade", GUCEF_NULL, GUCEF_NULL },
        { "viewSize", GUCEF_NULL, GUCEF_NULL }, { "exposure", GUCEF_NULL, GUCEF_NULL }, { "sunDirection", GUCEF_NULL, GUCEF_NULL }, { "sunIlluminance", GUCEF_NULL, GUCEF_NULL },
        { "vertexColor", GUCEF_NULL, GUCEF_NULL }, { "lightVector", GUCEF_NULL, GUCEF_NULL }, { "dynamicParameter", GUCEF_NULL, GUCEF_NULL },
        { "dynamicParameter", "group", "1" }, { "dynamicParameter", "group", "2" }, { "dynamicParameter", "group", "3" },
        { "particleColor", GUCEF_NULL, GUCEF_NULL }, { "particleRandom", GUCEF_NULL, GUCEF_NULL }, { "decalPosition", GUCEF_NULL, GUCEF_NULL }
    };
    // kind, from, to
    static const char* const transforms[][ 3 ] =
    {
        { "position", "world", "local" }, { "vector", "world", "local" }, { "position", "world", "view" }, { "vector", "world", "view" }, { "position", "world", "camera" },
        { "vector", "world", "tangent" }, { "position", "local", "world" }, { "vector", "local", "world" }, { "position", "view", "world" }, { "vector", "view", "world" }, { "vector", "tangent", "world" }
    };
    const UInt32 inputCount = sizeof( inputs ) / sizeof( inputs[ 0 ] );
    if ( index < inputCount )
    {
        what = inputs[ index ][ 0 ];
        return Input( graph, inputs[ index ][ 0 ], inputs[ index ][ 1 ], inputs[ index ][ 2 ] );
    }
    index -= inputCount;
    if ( sizeof( transforms ) / sizeof( transforms[ 0 ] ) == index )
    {
        what = "custom";
        const TIds in( 1, Parameter( graph, 0, 3 ) );
        CORE::CDataNode code;
        code.SetAttribute( "code", "float3 a = p * 0.5;\na.y = p.x > p.z ? sin( a.x ) : 0.25; // the larger one\nreturn lerp( a, p.zyx, 0.25 );" );
        code.SetAttribute( "outputWidth", 3 );
        code.SetValuesOfChildByName( "inputNames", CORE::CDataNode::TVariantVector( 1, CORE::CVariant( CORE::CString( "p" ) ) ) );
        return graph.AddNode( "custom", in, 3, &code );
    }
    if ( index > sizeof( transforms ) / sizeof( transforms[ 0 ] ) )
        return -1;
    what = "transform";
    CORE::CDataNode attributes;
    attributes.SetAttribute( "kind", transforms[ index ][ 0 ] );
    attributes.SetAttribute( "from", transforms[ index ][ 1 ] );
    attributes.SetAttribute( "to", transforms[ index ][ 2 ] );
    return Op( graph, "transform", Parameter( graph, 0, 3 ), -1, -1, -1, &attributes );
}

/*-------------------------------------------------------------------------*/

void
TestInputs( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material graphs: the inputs of the scene and the transformations have the values of the evaluator, in the axes of the engine and of a source in centimetres" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            static const Float32 sourceAxes[ 9 ] = { 0.0f, 0.0f, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f };
            hlms->GetGraphPassData().SetTime( 3.25f, 1.5f, 0.02f );
            hlms->GetGraphPassData().SetExposure( 0.75f );
            hlms->GetGraphPassData().SetSun( Ogre::Vector3( 0.6f, 0.0f, 0.8f ), Ogre::Vector3( 3.0f, 2.0f, 1.0f ) );
            for ( UInt32 source=0; source<2; ++source )
            {
                CGraphTestMaterials materials( *hlms );
                CMaterialTestScene scene( false );
                scene.GetCamera()->setPosition( 1.0f, 0.5f, 6.0f );     // looks along -z: the plane z = 0 moves by that in the picture
                scene.GetCamera()->setOrientation( Ogre::Quaternion::IDENTITY );
                TObjectData record;
                record.SetRandom( 0.3f );
                record.SetFade( 0.6f );
                for ( UInt32 c=0; c<(UInt32) TObjectData::UserValueCount; ++c )
                    record.SetUserValue( c, 0.8f - 0.2f * (Float32) ( c % 4 ) + 0.05f * (Float32) ( c / 4 ) );
                const UInt32 recordIndex = hlms->GetObjectData().Create( record );
                GUCEF::vector< CGraphValue > values;
                GUCEF::vector< const char* > names;
                for ( UInt32 i=0; ; ++i )
                {
                    TGraph graph;
                    if ( 1 == source )
                    {
                        graph.SetSourceAxes( sourceAxes );
                        graph.unitsPerMetre = 100.0f;
                    }
                    const char* what = "";
                    const Int32 node = AddInput( graph, i, what );
                    if ( node < 0 )
                        break;

                    // the plane is turned by 180 degrees about its normal and scaled
                    const Float32 x = -1.75f + 0.5f * (Float32) ( i % 8 ), y = -1.75f + 0.5f * (Float32) ( i / 8 );
                    const UInt32 size = CMaterialTestScene::PictureSize;
                    const Float32 halfWidth = 6.0f * 0.414213562f;
                    const Float32 column = (Float32) (UInt32) ( ( x / halfWidth * 0.5f + 0.5f ) * size ) + 0.5f;
                    const Float32 row = (Float32) (UInt32) ( ( 0.5f - y / halfWidth * 0.5f ) * size ) + 0.5f;
                    TEvaluator::SContext context;
                    context.worldPosition[ 0 ] = 1.0f + ( column / size * 2.0f - 1.0f ) * halfWidth;
                    context.worldPosition[ 1 ] = 0.5f + ( 1.0f - row / size * 2.0f ) * halfWidth;
                    context.worldPosition[ 2 ] = 0.0f;
                    context.objectPosition[ 0 ] = x + 1.0f; context.objectPosition[ 1 ] = y + 0.5f; context.objectPosition[ 2 ] = 0.0f;
                    for ( UInt32 c=0; c<3; ++c )
                        context.decalPosition[ c ] = context.objectPosition[ c ];       // a decal graph on an object
                    context.objectOrientation[ 0 ] = context.objectOrientation[ 1 ] = 0.0f; context.objectOrientation[ 2 ] = 1.0f;
                    context.normal[ 0 ] = context.normal[ 1 ] = 0.0f; context.normal[ 2 ] = 1.0f;
                    context.tangent[ 0 ] = -1.0f; context.tangent[ 1 ] = context.tangent[ 2 ] = 0.0f;
                    context.cameraPosition[ 0 ] = 1.0f; context.cameraPosition[ 1 ] = 0.5f; context.cameraPosition[ 2 ] = 6.0f;
                    context.time = 3.25f; context.gameTime = 1.5f; context.gameDelta = 0.02f;
                    context.pixelPosition[ 0 ] = column; context.pixelPosition[ 1 ] = (Float32) size - row;
                    context.screenPosition[ 0 ] = column / size; context.screenPosition[ 1 ] = 1.0f - row / size;
                    context.pixelDepth = 6.0f;
                    context.twoSidedSign = 1.0f;
                    context.perInstanceRandom = 0.3f; context.perInstanceFade = 0.6f;
                    context.viewSize[ 0 ] = context.viewSize[ 1 ] = (Float32) size;
                    context.exposure = 0.75f;
                    context.lightVector[ 0 ] = 0.6f; context.lightVector[ 1 ] = 0.0f; context.lightVector[ 2 ] = 0.8f;
                    context.particleRandom = 0.0f;      // a mesh has none
                    for ( UInt32 c=0; c<4; ++c )
                    {
                        context.particleColour[ c ] = 1.0f;
                        for ( UInt32 g=0; g<4; ++g )
                            context.dynamicParameters[ g ][ c ] = 0.8f - 0.2f * (Float32) c + 0.05f * (Float32) g;
                    }
                    context.sunDirection[ 0 ] = 0.6f; context.sunDirection[ 1 ] = 0.0f; context.sunDirection[ 2 ] = 0.8f;
                    context.sunIlluminance[ 0 ] = 3.0f; context.sunIlluminance[ 1 ] = 2.0f; context.sunIlluminance[ 2 ] = 1.0f;
                    for ( UInt32 r=0; r<3; ++r )
                    {
                        context.vertexColour[ r ] = 1.0f;
                        for ( UInt32 c=0; c<4; ++c )
                            context.objectToWorld[ r ][ c ] = context.worldToView[ r ][ c ] = 0.0f;
                        context.objectToWorld[ r ][ 3 ] = context.objectPosition[ r ];
                        context.worldToView[ r ][ r ] = 1.0f;
                        context.worldToView[ r ][ 3 ] = -context.cameraPosition[ r ];
                    }
                    context.objectToWorld[ 0 ][ 0 ] = context.objectToWorld[ 1 ][ 1 ] = -0.4f;
                    context.objectToWorld[ 2 ][ 2 ] = 0.4f;

                    const CGraphValue value( graph, node, context );
                    ASSERT_TRUE( value.isFinite );
                    ASSERT_TRUE( GUCEF_NULL != materials.Add( value.graph ) );
                    Ogre::Item* item = scene.AddItem( materials.GetName(), Ogre::Vector3( x + 1.0f, y + 0.5f, 0.0f ), 0.4f );
                    item->getParentNode()->setOrientation( 0.0f, 0.0f, 0.0f, 1.0f );
                    TObjectDataBuffer::Assign( *item->getSubItem( 0 ), recordIndex );
                    values.push_back( value );
                    names.push_back( what );
                }
                scene.Draw();
                UInt32 wrong = 0;
                for ( size_t i=0; i<values.size(); ++i )
                {
                    if ( !values[ i ].IsShown( scene, -1.75f + 0.5f * (Ogre::Real) ( i % 8 ), -1.75f + 0.5f * (Ogre::Real) ( i / 8 ), names[ i ] ) )
                    {
                        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Material graph tests: that was input " << (UInt32) i << " with source axes " << source );
                        ++wrong;
                    }
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Material graph tests on " << renderer << ": " << (UInt32) values.size() << " inputs, " << wrong << " differ from the evaluator" );
                ASSERT_TRUE( 0 == wrong && values.size() > 30 );
                hlms->GetObjectData().Release( recordIndex );
            }
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestParameters( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material graphs: parameters, collection entries and the values of an object change the picture without new shaders, and equal graphs share them" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            const UInt32 used = hlms->GetParameterBuffer().GetUsedSize();
            {
                CGraphTestMaterials materials( *hlms );
                CMaterialTestScene scene( false );
                const Float32 red[ 3 ] = { 1.0f, 0.0f, 0.0f }, green[ 3 ] = { 0.0f, 1.0f, 0.0f }, one = 1.0f, half = 0.5f;
                TGraph graph;
                graph.shadingModel = "unlit";
                ASSERT_TRUE( graph.AddParameter( "Colour", "float3", red, 3 ) );
                const UInt32 entry = graph.AddCollection( "world.gupmpc", "Level", "float" );
                graph.outputs[ "emissive" ] = Op( graph, "mul", graph.AddParameterNode( "Colour" ), graph.AddCollectionNode( entry ) );
                TBinding* first = materials.Add( graph );
                Ogre::Item* left = scene.AddItem( materials.GetName(), Ogre::Vector3( -1.0f, 0.0f, 0.0f ), 0.8f );
                TBinding* second = materials.Add( graph );
                scene.AddItem( materials.GetName(), Ogre::Vector3( 1.0f, 0.0f, 0.0f ), 0.8f );
                ASSERT_TRUE( GUCEF_NULL != first && GUCEF_NULL != second && 0 != first->GetParameterOffset() && first->GetParameterOffset() != second->GetParameterOffset() );
                ASSERT_TRUE( first->SetCollectionValue( "world.gupmpc", "Level", &one, 1 ) && second->SetCollectionValue( "world.gupmpc", "Level", &one, 1 ) );
                scene.Draw();
                ASSERT_TRUE( scene.Is( -1.0f, 0.0f, 255, 0, 0 ) && scene.Is( 1.0f, 0.0f, 255, 0, 0 ) );
                const UInt32 count = hlms->GetShaderCount();
                ASSERT_TRUE( 1 == count );

                ASSERT_TRUE( second->SetParameter( "Colour", green, 3 ) && first->SetCollectionValue( "world.gupmpc", "Level", &half, 1 ) );
                ASSERT_FALSE( second->SetParameter( "Level", green, 1 ) || second->SetParameter( "None", green, 1 ) || second->SetCollectionValue( "world.gupmpc", "Colour", green, 3 ) );
                scene.Draw();
                ASSERT_TRUE( scene.Is( -1.0f, 0.0f, 128, 0, 0 ) && scene.Is( 1.0f, 0.0f, 0, 255, 0 ) );
                ASSERT_TRUE( count == hlms->GetShaderCount() );

                // the object takes the values of the other material
                TObjectData record;
                record.SetParameterOffset( second->GetParameterOffset() );
                const UInt32 recordIndex = hlms->GetObjectData().Create( record );
                TObjectDataBuffer::Assign( *left->getSubItem( 0 ), recordIndex );
                scene.Draw();
                ASSERT_TRUE( scene.Is( -1.0f, 0.0f, 0, 255, 0 ) && scene.Is( 1.0f, 0.0f, 0, 255, 0 ) );
                ASSERT_TRUE( count == hlms->GetShaderCount() );
                hlms->GetObjectData().Release( recordIndex );
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Material graph tests on " << renderer << ": the parameter buffer had " << used << " float4 values and has " << hlms->GetParameterBuffer().GetUsedSize() );
            ASSERT_TRUE( used == hlms->GetParameterBuffer().GetUsedSize() );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestSurface( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material graphs: a lit surface with constants is that of the stock material, a normal turns the light, and the occlusion does not touch direct light but the ambient light" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CGraphTestMaterials materials( *hlms );
            CMaterialTestScene scene( false );
            for ( UInt32 i=0; i<4; ++i )
            {
                const Float32 metallic = 0 == i % 2 ? 0.0f : 1.0f, roughness = i < 2 ? 0.8f : 0.4f;
                TGraph graph;
                graph.outputs[ "baseColor" ] = Constant( graph, 0.8f, 0.5f, 0.2f );
                graph.outputs[ "metallic" ] = Constant( graph, metallic );
                graph.outputs[ "roughness" ] = Constant( graph, roughness );
                graph.outputs[ "specular" ] = Constant( graph, 0.375f );    // the stock metallic workflow has 3 %
                graph.outputs[ "ambientOcclusion" ] = Constant( graph, 0.25f );
                ASSERT_TRUE( GUCEF_NULL != materials.Add( graph ) );
                const Ogre::Real y = -1.5f + (Ogre::Real) i;
                scene.AddItem( materials.GetName(), Ogre::Vector3( -0.5f, y, 0.0f ), 0.8f );
                Ogre::HlmsPbsDatablock* stock = MakeMaterialTestDatablock( ( "pluginglueOGRENEXT_TestApp/GraphStock" + CORE::ToString( i ) ).C_String(), Ogre::Vector3( 0.8f, 0.5f, 0.2f ) );
                stock->setWorkflow( Ogre::HlmsPbsDatablock::MetallicWorkflow );
                stock->setMetalness( metallic );
                stock->setRoughness( roughness );
                scene.AddItem( stock->getNameStr()->c_str(), Ogre::Vector3( 0.5f, y, 0.0f ), 0.8f );
            }
            // the normals that look along the light and away from it
            TGraph graph;
            graph.outputs[ "baseColor" ] = Constant( graph, 1.0f, 1.0f, 1.0f );
            graph.outputs[ "roughness" ] = Constant( graph, 1.0f );
            graph.outputs[ "normal" ] = Constant( graph, 0.0f, -1.0f, 0.1f );
            graph.tangentSpaceNormal = false;
            ASSERT_TRUE( GUCEF_NULL != materials.Add( graph ) );
            scene.AddItem( materials.GetName(), Ogre::Vector3( 1.5f, 1.0f, 0.0f ), 0.8f );
            TGraph towards( graph );
            towards.outputs[ "normal" ] = Constant( towards, 0.0f, 0.7071f, 0.7071f );
            ASSERT_TRUE( GUCEF_NULL != materials.Add( towards ) );
            scene.AddItem( materials.GetName(), Ogre::Vector3( 1.5f, -1.0f, 0.0f ), 0.8f );
            // the same in the space of the tangents, whose y is up on this mesh
            TGraph tangent( towards );
            tangent.tangentSpaceNormal = true;
            ASSERT_TRUE( GUCEF_NULL != materials.Add( tangent ) );
            scene.AddItem( materials.GetName(), Ogre::Vector3( 1.5f, 0.0f, 0.0f ), 0.8f );
            scene.AddLight( Ogre::Light::LT_DIRECTIONAL, Ogre::Vector3::ZERO, Ogre::Vector3( 0.0f, -1.0f, -1.0f ), 3.0f );
            scene.Draw();
            for ( UInt32 i=0; i<4; ++i )
            {
                const Ogre::Real y = -1.5f + (Ogre::Real) i;
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Material graph tests on " << renderer << ": the stock surface is " << scene.Byte( 0.5f, y, 0 ) << "," << scene.Byte( 0.5f, y, 1 ) << "," << scene.Byte( 0.5f, y, 2 ) );
                ASSERT_TRUE( scene.Is( -0.5f, y, scene.Byte( 0.5f, y, 0 ), scene.Byte( 0.5f, y, 1 ), scene.Byte( 0.5f, y, 2 ), 1 ) );
            }
            ASSERT_TRUE( scene.Byte( 0.5f, -1.5f, 0 ) > 20 && scene.Byte( 0.5f, -1.5f, 0 ) > scene.Byte( 0.5f, -1.5f, 2 ) );
            ASSERT_TRUE( scene.Byte( 1.5f, 1.0f, 0 ) < 5 && scene.Byte( 1.5f, -1.0f, 0 ) > 100 );
            ASSERT_TRUE( abs( scene.Byte( 1.5f, 0.0f, 0 ) - scene.Byte( 1.5f, -1.0f, 0 ) ) <= 3 );

            // the ambient light of a surface with the occlusion 0.25
            const Int32 direct = scene.Byte( 0.5f, -1.5f, 0 );
            scene.GetSceneManager()->setAmbientLight( Ogre::ColourValue( 1.0f, 1.0f, 1.0f ), Ogre::ColourValue( 1.0f, 1.0f, 1.0f ), Ogre::Vector3::UNIT_Y );
            scene.Draw();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Material graph tests on " << renderer << ": direct light " << direct << ", with ambient light " << scene.Byte( 0.5f, -1.5f, 0 ) << ", occluded " << scene.Byte( -0.5f, -1.5f, 0 ) );
            ASSERT_TRUE( abs( ( scene.Byte( 0.5f, -1.5f, 0 ) - direct ) - 4 * ( scene.Byte( -0.5f, -1.5f, 0 ) - direct ) ) <= 6 && scene.Byte( 0.5f, -1.5f, 0 ) > direct + 20 );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestBlending( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material graphs: the blend modes draw over what is behind them" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CGraphTestMaterials materials( *hlms );
            CMaterialTestScene scene( false );
            TGraph behind;
            behind.shadingModel = "unlit";
            behind.outputs[ "emissive" ] = Constant( behind, 0.0f, 0.5f, 0.0f );
            ASSERT_TRUE( GUCEF_NULL != materials.Add( behind ) );
            scene.AddItem( materials.GetName(), Ogre::Vector3( 0.0f, 0.0f, -0.1f ), 10.0f );

            const char* const modes[ 5 ] = { "translucent", "additive", "modulate", "alphaComposite", "alphaHoldout" };
            for ( UInt32 i=0; i<5; ++i )
            {
                TGraph graph;
                graph.shadingModel = "unlit";
                graph.blend = modes[ i ];
                graph.outputs[ "emissive" ] = Constant( graph, 0.8f, 0.4f, 0.0f );
                graph.outputs[ "opacity" ] = Constant( graph, 0.5f );
                ASSERT_TRUE( GUCEF_NULL != materials.Add( graph ) );
                scene.AddItem( materials.GetName(), Ogre::Vector3( -2.0f + (Ogre::Real) i, 0.0f, 0.0f ), 0.8f );
            }
            scene.Draw();
            const bool isTranslucent = scene.Is( -2.0f, 0.0f, 102, 115, 0 );
            const bool isAdditive = scene.Is( -1.0f, 0.0f, 102, 179, 0 );
            const bool isModulate = scene.Is( 0.0f, 0.0f, 0, 51, 0 );
            const bool isComposite = scene.Is( 1.0f, 0.0f, 204, 166, 0 );
            const bool isHoldout = scene.Is( 2.0f, 0.0f, 0, 64, 0 );
            ASSERT_TRUE( isTranslucent && isAdditive && isModulate && isComposite && isHoldout );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestTexturesAndColours( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material graphs: textures, the size of a texture, and the colours and UV sets of the vertices reach the surface" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CGraphTestMaterials materials( *hlms );
            CMaterialTestScene scene( false );
            hlms->GetGraphPassData().SetSun( Ogre::Vector3::UNIT_Z, Ogre::Vector3( 1.0f, 1.0f, 1.0f ) );
            Ogre::TextureGpu* texture = MakeMaterialTestTexture( "GraphTexture", 64, 128, 192, 255 );

            const char* const mips[ 3 ] = { "default", "level", "bias" };
            for ( UInt32 i=0; i<3; ++i )
            {
                TGraph graph;
                ASSERT_TRUE( graph.AddTexture( "Known", "2d", false ) );
                CORE::CDataNode attributes;
                attributes.SetAttribute( "mip", mips[ i ] );
                const Int32 sample = Op( graph, "sample2d", graph.AddTextureNode( "Known" ), Input( graph, "texCoord" ), 0 == i ? -1 : Constant( graph, 0.0f ), -1, &attributes );
                graph.outputs[ "emissive" ] = Swizzle( graph, sample, "xyz" );
                graph.shadingModel = "unlit";
                ASSERT_TRUE( GUCEF_NULL != materials.Add( graph, texture ) );
                scene.AddItem( materials.GetName(), Ogre::Vector3( -1.5f + (Ogre::Real) i, 1.0f, 0.0f ), 0.8f );
            }
            {
                TGraph graph;
                ASSERT_TRUE( graph.AddTexture( "Known", "2d", false ) );
                graph.outputs[ "emissive" ] = Swizzle( graph, Op( graph, "div", Op( graph, "textureSize", graph.AddTextureNode( "Known" ) ), Constant( graph, 8.0f ) ), "xy0" );
                graph.shadingModel = "unlit";
                ASSERT_TRUE( GUCEF_NULL != materials.Add( graph, texture ) );
                scene.AddItem( materials.GetName(), Ogre::Vector3( 1.5f, 1.0f, 0.0f ), 0.8f );
                CORE::CString problem;
                TBinding missing( *hlms, *MakeMaterialTestDatablock( "pluginglueOGRENEXT_TestApp/GraphMissing", Ogre::Vector3( 1.0f, 1.0f, 1.0f ) ) );
                ASSERT_FALSE( missing.Create( graph, TBinding::TTextureMap(), "General", problem ) );
                ASSERT_TRUE( problem.HasSubstr( "Known" ) >= 0 );
            }
            {
                // the vertex shader makes the UV set 0: the parallax of height 0 leaves it where it is, without shadow and offset
                TGraph graph;
                ASSERT_TRUE( graph.AddTexture( "Known", "2d", false ) );
                const Int32 object = graph.AddTextureNode( "Known" ), zero = Constant( graph, 0.0f ), steps = Constant( graph, 8.0f );
                const char* const outputs[ 3 ] = { "uv", "pixelDepthOffset", "shadow" };
                Int32 results[ 3 ];
                for ( UInt32 i=0; i<3; ++i )
                {
                    CORE::CDataNode attributes;
                    attributes.SetAttribute( "outputs", outputs[ i ] );
                    TIds in;
                    in.push_back( object ); in.push_back( Input( graph, "texCoord" ) ); in.push_back( Parameter( graph, 0, 1 ) ); in.push_back( steps ); in.push_back( steps ); in.push_back( zero );
                    results[ i ] = graph.AddNode( "pom", in, 0 == i ? 2 : 1, &attributes );
                }
                graph.outputs[ "customizedUV0" ] = Swizzle( graph, Constant( graph, 0.25f, 0.75f, 0.0f ), "xy" );
                graph.outputs[ "emissive" ] = Op( graph, "append", Op( graph, "add", results[ 0 ], results[ 1 ] ), results[ 2 ] );
                graph.shadingModel = "unlit";
                TBinding* binding = materials.Add( graph, texture );
                const Float32 none = 0.0f;
                ASSERT_TRUE( GUCEF_NULL != binding && binding->SetParameter( "P0", &none, 1 ) );
                scene.AddItem( materials.GetName(), Ogre::Vector3( 1.5f, -1.0f, 0.0f ), 0.8f );
            }
            {
                // a mesh with colours and two UV sets
                TGraph graph;
                graph.shadingModel = "unlit";
                const Int32 uv = Swizzle( graph, Input( graph, "texCoord", "set", "1" ), "xy0" );
                graph.outputs[ "emissive" ] = Op( graph, "add", Swizzle( graph, Input( graph, "vertexColor" ), "00z" ), uv );
                ASSERT_TRUE( GUCEF_NULL != materials.Add( graph ) );
                Ogre::ManualObject* mesh = scene.GetSceneManager()->createManualObject();
                mesh->begin( materials.GetName(), Ogre::OT_TRIANGLE_LIST );
                const Ogre::Real corners[ 4 ][ 2 ] = { { -0.4f, -0.4f }, { 0.4f, -0.4f }, { 0.4f, 0.4f }, { -0.4f, 0.4f } };
                for ( UInt32 i=0; i<4; ++i )
                {
                    mesh->position( corners[ i ][ 0 ], corners[ i ][ 1 ], 0.0f );
                    mesh->normal( 0.0f, 0.0f, 1.0f );
                    mesh->colour( 0.0f, 0.0f, 0.5f, 1.0f );
                    mesh->textureCoord( 0.0f, 0.0f );
                    mesh->textureCoord( 0.25f, 0.75f );
                }
                mesh->quad( 0, 1, 2, 3 );
                mesh->end();
                scene.GetSceneManager()->getRootSceneNode()->createChildSceneNode( Ogre::SCENE_DYNAMIC, Ogre::Vector3( 0.0f, -1.0f, 0.0f ) )->attachObject( mesh );
            }
            scene.Draw();
            for ( UInt32 i=0; i<3; ++i )
                ASSERT_TRUE( scene.Is( -1.5f + (Ogre::Real) i, 1.0f, 64, 128, 192 ) );
            ASSERT_TRUE( scene.Is( 1.5f, 1.0f, 128, 128, 0 ) );
            ASSERT_TRUE( scene.Is( 0.0f, -1.0f, 64, 191, 128 ) );
            ASSERT_TRUE( scene.Is( 1.5f, -1.0f, 64, 191, 255 ) );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

/** The colour of the texel ( x, y ) of a slice: all three values differ from those of its neighbours */
Ogre::ColourValue
SliceColour( UInt32 x, UInt32 y, UInt32 slice )
{GUCEF_TRACE;

    return Ogre::ColourValue( ( 16.0f + 28.0f * (Float32) x ) / 255.0f, ( 16.0f + 28.0f * (Float32) y ) / 255.0f, ( 30.0f + 40.0f * (Float32) slice ) / 255.0f, 1.0f );
}

/** 8 x 8 texels with one mip level, as an array or a cube */
Ogre::TextureGpu*
MakeSlices( const char* name, UInt32 slices, Ogre::TextureTypes::TextureTypes type )
{GUCEF_TRACE;

    Ogre::TextureGpuManager* textures = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager();
    Ogre::TextureGpu* texture = textures->findTextureNoThrow( name );
    if ( GUCEF_NULL != texture )
        return texture;
    Ogre::Image2 image;
    image.createEmptyImage( 8, 8, slices, type, Ogre::PFG_RGBA8_UNORM );
    for ( UInt32 texel=0; texel<64 * slices; ++texel )
        image.setColourAt( SliceColour( texel % 8, texel / 8 % 8, texel / 64 ), texel % 8, texel / 8 % 8, texel / 64 );
    texture = textures->createTexture( name, Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::ManualTexture, type );
    texture->setResolution( 8, 8, slices );
    texture->setPixelFormat( Ogre::PFG_RGBA8_UNORM );
    texture->_transitionTo( Ogre::GpuResidency::Resident, GUCEF_NULL );
    texture->_setNextResidencyStatus( Ogre::GpuResidency::Resident );
    image.uploadTo( texture, 0, 0 );    // a manual texture is ready since it is resident
    return texture;
}

/** A texture of a graph that is not filtered */
void
AddPointTexture( TGraph& graph, const char* name, const char* kind )
{GUCEF_TRACE;

    graph.AddTexture( name, kind, false );
    for ( CORE::CDataNode* texture=graph.textures.GetFirstChild(); GUCEF_NULL != texture; texture=texture->GetNext() )
        texture->SetAttribute( "filter", "point" );
}

/** The arrays and cubes of the tests as the evaluator reads them */
class CSliceSampler : public TEvaluator::CITextureSampler
{
    public:

    virtual bool Sample( const CORE::CString& texture, const Float32* uvw, UInt32, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( "Known" != texture )
            return false;
        const Ogre::ColourValue colour = SliceColour( (UInt32) ( uvw[ 0 ] * 8.0f ), (UInt32) ( uvw[ 1 ] * 8.0f ), (UInt32) uvw[ 2 ] );
        for ( UInt32 c=0; c<4; ++c )
            rgba[ c ] = colour[ c ];
        return true;
    }
};

/*-------------------------------------------------------------------------*/

void
TestArraysAndCubes( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material graphs: an array gives the slice of the evaluator, and a second cube the texels of the first one in every direction" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CGraphTestMaterials materials( *hlms );
            CMaterialTestScene scene( false );
            Ogre::TextureGpu* slices = MakeSlices( "GraphSlices", 4, Ogre::TextureTypes::Type2DArray );
            static const Float32 places[ 5 ][ 3 ] = { { 0.1f, 0.3f, 0.0f }, { 0.3f, 0.7f, 1.4f }, { 0.55f, 0.2f, 1.6f }, { 0.9f, 0.9f, 3.0f }, { 0.7f, 0.4f, -2.0f } };
            const char* const mips[ 4 ] = { "default", "level", "bias", "grad" };
            Float32 expected[ 5 ][ 4 ];
            for ( UInt32 i=0; i<5; ++i )
            {
                TGraph graph;
                AddPointTexture( graph, "Known", "2dArray" );
                graph.AddParameter( "Place", "float3", places[ i ], 3 );
                CORE::CDataNode attributes;
                attributes.SetAttribute( "mip", mips[ i % 4 ] );
                const Int32 extra = 3 == i ? Swizzle( graph, Constant( graph, 0.0f, 0.0f, 0.0f ), "xy" ) : ( 0 == i % 4 ? -1 : Constant( graph, 0.0f ) );
                const Int32 sample = Op( graph, "sample2d", graph.AddTextureNode( "Known" ), graph.AddParameterNode( "Place" ), extra, 3 == i ? extra : -1, &attributes );
                graph.outputs[ "emissive" ] = Swizzle( graph, sample, "xyz" );
                graph.shadingModel = "unlit";
                CSliceSampler sampler;
                TEvaluator evaluator( graph, sampler );
                UInt32 width = 0;
                ASSERT_TRUE( evaluator.Evaluate( "emissive", TEvaluator::SContext(), expected[ i ], width ) );
                ASSERT_TRUE( GUCEF_NULL != materials.Add( graph, slices ) );
                scene.AddItem( materials.GetName(), Ogre::Vector3( -2.0f + (Ogre::Real) i, 2.0f, 0.0f ), 0.6f );
            }

            // the same texels as a cube of the pixel shader and as an array of its faces
            Ogre::TextureGpu* cube = MakeSlices( "GraphCube", 6, Ogre::TextureTypes::TypeCube );
            static const Float32 directions[ 18 ][ 3 ] =
            {
                { 1.0f, 0.3f, 0.6f }, { 1.0f, -0.7f, -0.2f }, { 2.0f, 1.0f, -1.6f }, { -1.0f, 0.3f, 0.6f }, { -1.0f, -0.7f, -0.2f }, { -2.0f, 1.0f, -1.6f },
                { 0.3f, 1.0f, 0.6f }, { -0.7f, 1.0f, -0.2f }, { 1.0f, 2.0f, -1.6f }, { 0.3f, -1.0f, 0.6f }, { -0.7f, -1.0f, -0.2f }, { 1.0f, -2.0f, -1.6f },
                { 0.3f, 0.6f, 1.0f }, { -0.7f, -0.2f, 1.0f }, { 1.0f, -1.6f, 2.0f }, { 0.3f, 0.6f, -1.0f }, { -0.7f, -0.2f, -1.0f }, { 1.0f, -1.6f, -2.0f }
            };
            for ( UInt32 i=0; i<36; ++i )
            {
                TGraph graph;
                const bool isSecond = i >= 18;
                AddPointTexture( graph, "Known", "cube" );
                graph.AddParameter( "Direction", "float3", directions[ i % 18 ], 3 );
                CORE::CDataNode attributes;
                attributes.SetAttribute( "mip", 0 == i % 2 ? "default" : "level" );
                Int32 result = -1;
                TBinding::TTextureMap textures;
                textures[ "Known" ] = cube;
                if ( isSecond )
                {
                    AddPointTexture( graph, "Other", "cube" );
                    textures[ "Other" ] = cube;
                    const Int32 first = Op( graph, "sampleCube", graph.AddTextureNode( "Known" ), graph.AddParameterNode( "Direction" ) );
                    const Int32 second = Op( graph, "sampleCube", graph.AddTextureNode( "Other" ), graph.AddParameterNode( "Direction" ), 0 == i % 2 ? -1 : Constant( graph, 0.0f ), -1, &attributes );
                    result = Op( graph, "add", Op( graph, "mul", first, Constant( graph, 0.0001f ) ), second );
                }
                else
                    result = Op( graph, "sampleCube", graph.AddTextureNode( "Known" ), graph.AddParameterNode( "Direction" ), 0 == i % 2 ? -1 : Constant( graph, 0.0f ), -1, &attributes );
                graph.outputs[ "emissive" ] = Swizzle( graph, result, "xyz" );
                graph.shadingModel = "unlit";
                const CORE::CString name = "pluginglueOGRENEXT_TestApp/GraphCube" + CORE::ToString( i );
                ASSERT_TRUE( GUCEF_NULL != materials.Add( graph, name, textures ) );
                scene.AddItem( name.C_String(), Ogre::Vector3( -2.1f + 0.45f * (Ogre::Real) ( i % 9 ), 1.0f - 0.7f * (Ogre::Real) ( i / 9 ), 0.0f ), 0.36f );
            }
            scene.Draw();
            for ( UInt32 i=0; i<5; ++i )
            {
                Int32 bytes[ 3 ];
                for ( UInt32 c=0; c<3; ++c )
                    bytes[ c ] = (Int32) ( expected[ i ][ c ] * 255.0f + 0.5f );
                ASSERT_TRUE( scene.Is( -1.9f + (Ogre::Real) i, 2.0f, bytes[ 0 ], bytes[ 1 ], bytes[ 2 ] ) );
            }
            for ( UInt32 i=0; i<18; ++i )
            {
                const Ogre::Real x = -2.05f + 0.45f * (Ogre::Real) ( i % 9 ), y = 1.0f - 0.7f * (Ogre::Real) ( i / 9 );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Material graph tests on " << renderer << ": direction " << i << " of the cube is " << scene.Byte( x, y, 0 ) << "," << scene.Byte( x, y, 1 ) << "," << scene.Byte( x, y, 2 ) <<
                           ", of its faces " << scene.Byte( x, y - 1.4f, 0 ) << "," << scene.Byte( x, y - 1.4f, 1 ) << "," << scene.Byte( x, y - 1.4f, 2 ) );
                ASSERT_TRUE( 30 + 40 * (Int32) ( i / 3 ) <= scene.Byte( x, y, 2 ) + 3 && 30 + 40 * (Int32) ( i / 3 ) >= scene.Byte( x, y, 2 ) - 3 );
                ASSERT_TRUE( scene.Is( x, y - 1.4f, scene.Byte( x, y, 0 ), scene.Byte( x, y, 1 ), scene.Byte( x, y, 2 ) ) );
            }
            ASSERT_TRUE( hlms->IsInOtherLanguages( "GucefGraphCubeFace" ) );

            // a slice of a texture that has none
            TGraph graph;
            CORE::CString problem;
            MATERIAL::CMaterialGraphStagePlan plan;
            AddPointTexture( graph, "Known", "2d" );
            graph.outputs[ "emissive" ] = Swizzle( graph, Op( graph, "sample2d", graph.AddTextureNode( "Known" ), Constant( graph, 0.1f, 0.2f, 0.3f ) ), "xyz" );
            ASSERT_FALSE( plan.Build( graph, problem ) );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestLayerTextures( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material graphs: a layer of a terrain samples a slice of an array and a direction of a cube" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CGraphTestMaterials materials( *hlms );
            Ogre::TextureGpu* cube = MakeSlices( "GraphCube", 6, Ogre::TextureTypes::TypeCube );
            const char* const name = "pluginglueOGRENEXT_TestApp/LayerTextures";
            Ogre::HlmsPbsDatablock* datablock = MakeMaterialTestDatablock( name, Ogre::Vector3( 1.0f, 1.0f, 1.0f ) );
            datablock->setWorkflow( Ogre::HlmsPbsDatablock::MetallicWorkflow );
            datablock->setTexture( Ogre::PBSM_DIFFUSE, MakeSlices( "GraphSlices", 4, Ogre::TextureTypes::Type2DArray ) );
            datablock->setTexture( Ogre::PBSM_DETAIL0, TBinding::GetFaces( *cube ) );
            ASSERT_TRUE( Ogre::TextureTypes::Type2DArray == TBinding::GetFaces( *cube )->getTextureType() );
            const char* const slots[ 2 ][ 2 ] = { { "diffuse_map", "texIndex_diffuseIdx" }, { "detail_map0", "texIndex_detailMapIdx0" } };
            const Float32 places[ 2 ][ 3 ] = { { 0.3125f, 0.6875f, 2.0f }, { 0.375f, -0.625f, -1.0f } };
            TExtension extension;
            CORE::CString text = "GucefLayerSurface gucefLayer;\nfloat3 layers[ 2 ];\n", problem;
            UInt32 offsets[ 2 ], sizes[ 2 ];
            Float32 expected[ 4 ];
            for ( UInt32 i=0; i<2; ++i )
            {
                TGraph graph;
                AddPointTexture( graph, "Known", 0 == i ? "2dArray" : "cube" );
                graph.AddParameter( "Place", "float3", places[ i ], 3 );
                const Int32 sample = Op( graph, 0 == i ? "sample2d" : "sampleCube", graph.AddTextureNode( "Known" ), graph.AddParameterNode( "Place" ) );
                graph.outputs[ "emissive" ] = Swizzle( graph, sample, "xyz" );
                if ( 0 == i )
                {
                    CSliceSampler sampler;
                    TEvaluator evaluator( graph, sampler );
                    UInt32 width = 0;
                    ASSERT_TRUE( evaluator.Evaluate( "emissive", TEvaluator::SContext(), expected, width ) );
                }
                MATERIAL::CMaterialGraphStagePlan plan;
                TWriter writer;
                ASSERT_TRUE( plan.Build( graph, problem ) && writer.WriteLayer( plan, problem ) );
                sizes[ i ] = writer.GetValueSize();
                offsets[ i ] = hlms->GetParameterBuffer().Allocate( sizes[ i ] );
                GUCEF::vector< Float32 > values( 4 * sizes[ i ], 0.0f );
                for ( UInt32 c=0; c<3; ++c )
                    values[ c ] = places[ i ][ c ];
                hlms->GetParameterBuffer().Write( offsets[ i ], &values[ 0 ], sizes[ i ] );
                writer.AddTo( extension );
                text += "gucefParameterOffset = " + CORE::ToString( offsets[ i ] ) + "u;\n";
                text += CORE::CString( "#define gucefLayerTexture0 textureMaps@value( " ) + slots[ i ][ 0 ] + "_idx )\n#define gucefLayerSampler0 samplerState@value( " + slots[ i ][ 0 ] + "_sampler )\n#define gucefLayerSlice0 " + slots[ i ][ 1 ] + "\n";
                text += writer.GetPixelText();
                text += "#undef gucefLayerTexture0\n#undef gucefLayerSampler0\n#undef gucefLayerSlice0\nlayers[ " + CORE::ToString( i ) + " ] = gucefLayer.emissive;\n";

                if ( 1 == i )
                {
                    // the same direction of the cube without a layer
                    TBinding::TTextureMap textures;
                    textures[ "Known" ] = cube;
                    graph.shadingModel = "unlit";
                    ASSERT_TRUE( GUCEF_NULL != materials.Add( graph, "pluginglueOGRENEXT_TestApp/LayerCube", textures ) );
                }
            }
            extension.SetProperty( "gucef_graph_ps_uv0", 1, TExtension::PASS_COLOUR );
            text += "float3 gucefSurfaceBaseColor = float3( 0.0, 0.0, 0.0 );\nfloat gucefSurfaceMetallic = 0.0;\nfloat gucefSurfaceSpecular = 0.0;\nfloat gucefSurfaceRoughness = 1.0;\n"
                    "float3 gucefSurfaceEmissive = gucefUv0.x < 0.5 ? layers[ 0 ] : layers[ 1 ];\nfloat gucefSurfaceOpacity = 1.0;\nfloat gucefSurfaceOcclusion = 1.0;\nfloat3 gucefSurfaceNormal = float3( 0.0, 0.0, 1.0 );\n";
            extension.SetPiece( Ogre::PixelShader, "GucefGraph_ps_code", text, TExtension::PASS_COLOUR );
            hlms->SetMaterialExtension( *datablock, extension );
            {
                CMaterialTestScene scene( false );
                scene.AddItem( name, Ogre::Vector3( 0.0f, 0.5f, 0.0f ), 1.0f );
                scene.AddItem( "pluginglueOGRENEXT_TestApp/LayerCube", Ogre::Vector3( 0.0f, -1.0f, 0.0f ), 1.0f );
                scene.Draw();
                ASSERT_TRUE( scene.Is( -0.25f, 0.5f, (Int32) ( expected[ 0 ] * 255.0f + 0.5f ), (Int32) ( expected[ 1 ] * 255.0f + 0.5f ), (Int32) ( expected[ 2 ] * 255.0f + 0.5f ) ) );
                ASSERT_TRUE( scene.Byte( 0.2f, -1.0f, 2 ) >= 27 + 40 * 5 );      // the face against z
                ASSERT_TRUE( scene.Is( 0.25f, 0.5f, scene.Byte( 0.2f, -1.0f, 0 ), scene.Byte( 0.2f, -1.0f, 1 ), scene.Byte( 0.2f, -1.0f, 2 ) ) );
            }
            hlms->SetMaterialExtension( *datablock, TExtension() );
            for ( UInt32 i=0; i<2; ++i )
                hlms->GetParameterBuffer().Free( offsets[ i ], sizes[ i ] );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestVertexTextures( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material graphs: textures, arrays and cubes in the vertex shader move the object and the shadow of a material without a mask" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CGraphTestMaterials materials( *hlms );
            CMaterialTestScene scene( true );
            const char* const ground = "pluginglueOGRENEXT_TestApp/GraphGround";
            MakeMaterialTestDatablock( ground, Ogre::Vector3( 1.0f, 1.0f, 1.0f ) );
            scene.AddItem( ground, Ogre::Vector3::ZERO, 10.0f );
            CORE::CDataNode level;
            level.SetAttribute( "mip", "level" );

            // the texture is ( 1, 0, 0 ): the object moves by one metre
            Ogre::TextureGpu* moving = MakeMaterialTestTexture( "GraphMove", 255, 0, 0, 255 );
            for ( UInt32 i=0; i<2; ++i )
            {
                TGraph graph;
                graph.shadingModel = "unlit";
                AddPointTexture( graph, "Known", "2d" );
                const Int32 sample = Swizzle( graph, Op( graph, "sample2d", graph.AddTextureNode( "Known" ), Input( graph, "texCoord" ), Constant( graph, 0.0f ), -1, &level ), "xyz" );
                graph.outputs[ "worldPositionOffset" ] = sample;
                graph.outputs[ "emissive" ] = Constant( graph, 0.0f, 1.0f, 0.0f );
                if ( 1 == i )
                {
                    // with a mask the shadow map has the textures for the pixel shader as well
                    graph.blend = "masked";
                    graph.outputs[ "opacityMask" ] = Swizzle( graph, Op( graph, "sample2d", graph.AddTextureNode( "Known" ), Input( graph, "texCoord" ) ), "x" );
                }
                ASSERT_TRUE( GUCEF_NULL != materials.Add( graph, moving ) );
                scene.AddItem( materials.GetName(), Ogre::Vector3( -1.5f, 1.2f - 2.0f * (Ogre::Real) i, 0.5f ), 0.6f );
            }

            // a slice and a face, seen as the UV set 0
            Ogre::TextureGpu* sources[ 2 ] = { MakeSlices( "GraphSlices", 4, Ogre::TextureTypes::Type2DArray ), MakeSlices( "GraphCube", 6, Ogre::TextureTypes::TypeCube ) };
            for ( UInt32 i=0; i<2; ++i )
            {
                TGraph graph;
                graph.shadingModel = "unlit";
                AddPointTexture( graph, "Known", 0 == i ? "2dArray" : "cube" );
                const Int32 place = 0 == i ? Constant( graph, 0.55f, 0.2f, 2.0f ) : Constant( graph, 0.3f, 0.6f, 1.0f );
                graph.outputs[ "customizedUV0" ] = Swizzle( graph, Op( graph, 0 == i ? "sample2d" : "sampleCube", graph.AddTextureNode( "Known" ), place, Constant( graph, 0.0f ), -1, &level ), "zy" );
                graph.outputs[ "emissive" ] = Swizzle( graph, Input( graph, "texCoord" ), "xy0" );
                ASSERT_TRUE( GUCEF_NULL != materials.Add( graph, sources[ i ] ) );
                scene.AddItem( materials.GetName(), Ogre::Vector3( 1.8f, 1.2f - 2.0f * (Ogre::Real) i, 0.5f ), 0.6f );
            }

            // the shadows are 0.5 below the objects
            scene.AddLight( Ogre::Light::LT_DIRECTIONAL, Ogre::Vector3::ZERO, Ogre::Vector3( 0.0f, -2.0f, -1.0f ), 5.0f );
            scene.Draw();
            for ( UInt32 i=0; i<2; ++i )
            {
                const Ogre::Real y = -2.0f * (Ogre::Real) i;
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Material graph tests on " << renderer << ": moved by a texture: the object " << scene.Byte( -0.55f, 1.3f + y, 1 ) << ", its shadow " << scene.Byte( -0.5f, 0.2f + y, 0 ) <<
                           ", the shadow of its old place " << scene.Byte( -1.5f, 0.2f + y, 0 ) );
                ASSERT_TRUE( scene.Is( -0.55f, 1.3f + y, 0, 255, 0 ) && scene.Byte( -1.6f, 1.3f + y, 0 ) > 80 );
                ASSERT_TRUE( scene.Byte( -0.5f, 0.2f + y, 0 ) < 10 && scene.Byte( -1.5f, 0.2f + y, 0 ) > 80 );
            }
            // column 4 and row 1 of the slice 2; the face +z has the place ( 0.65, 0.2 )
            ASSERT_TRUE( scene.Is( 1.85f, 1.25f, 110, 44, 0 ) );
            ASSERT_TRUE( scene.Is( 1.85f, -0.75f, 190, 44, 0 ) );
            ASSERT_TRUE( hlms->IsInOtherLanguages( "gucefOffsetWS" ) );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestParticles( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material graphs: billboards show the colour and the random value of each particle" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CGraphTestMaterials materials( *hlms );
            CMaterialTestScene scene( false );
            for ( UInt32 i=0; i<2; ++i )
            {
                TGraph graph;
                graph.shadingModel = "unlit";
                if ( 0 == i )
                    graph.outputs[ "emissive" ] = Op( graph, "append", Swizzle( graph, Input( graph, "particleColor" ), "xy" ), Input( graph, "particleRandom" ) );
                else
                {
                    graph.outputs[ "emissive" ] = Swizzle( graph, Input( graph, "texCoord" ), "xy1" );
                    graph.outputs[ "customizedUV0" ] = Op( graph, "append", Input( graph, "particleRandom" ), Swizzle( graph, Input( graph, "particleColor" ), "z" ) );
                }
                ASSERT_TRUE( GUCEF_NULL != materials.Add( graph ) );
                Ogre::v1::BillboardSet* set = scene.GetSceneManager()->createBillboardSet();
                set->setShadedVertices( true );
                set->setDatablock( hlms->getDatablock( materials.GetName() ) );
                set->setDefaultDimensions( 0.8f, 0.8f );
                for ( UInt32 b=0; b<3; ++b )
                {
                    Ogre::v1::Billboard* billboard = set->createBillboard( Ogre::Vector3( -1.5f + 1.5f * (Ogre::Real) b, 1.0f - 2.0f * (Ogre::Real) i, 0.0f ), Ogre::ColourValue( 0.2f, 0.4f + 0.2f * (Ogre::Real) b, 0.6f, 1.0f ) );
                    billboard->mRandom = 0.25f + 0.25f * (Ogre::Real) b;
                    if ( 2 == b )
                        billboard->setRotation( Ogre::Degree( 90.0f ) );
                }
                scene.GetSceneManager()->getRootSceneNode()->createChildSceneNode()->attachObject( set );
            }
            scene.Draw();
            for ( UInt32 b=0; b<3; ++b )
            {
                const Ogre::Real x = -1.45f + 1.5f * (Ogre::Real) b;
                const Int32 random = (Int32) ( 255.0f * ( 0.25f + 0.25f * (Float32) b ) + 0.5f );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Material graph tests on " << renderer << ": particle " << b << ": " << scene.Byte( x, 1.0f, 0 ) << " " << scene.Byte( x, 1.0f, 1 ) << " " << scene.Byte( x, 1.0f, 2 ) <<
                           ", of the vertex stage " << scene.Byte( x, -1.0f, 0 ) << " " << scene.Byte( x, -1.0f, 1 ) << " " << scene.Byte( x, -1.0f, 2 ) << ", random value " << random );
                ASSERT_TRUE( scene.Is( x, 1.0f, 51, 102 + 51 * (Int32) b, random ) );
                ASSERT_TRUE( scene.Is( x, -1.0f, random, 153, 255 ) );
            }
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestShadows( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material graphs: a world position offset moves the object and its shadow, and an opacity mask cuts both" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CGraphTestMaterials materials( *hlms );
            CMaterialTestScene scene( true );
            const char* const ground = "pluginglueOGRENEXT_TestApp/GraphGround";
            MakeMaterialTestDatablock( ground, Ogre::Vector3( 1.0f, 1.0f, 1.0f ) );
            scene.AddItem( ground, Ogre::Vector3::ZERO, 10.0f );

            // moves by its parameter: 100 units are one metre
            const Float32 offset[ 3 ] = { 100.0f, 0.0f, 0.0f };
            TGraph moved;
            moved.shadingModel = "unlit";
            moved.unitsPerMetre = 100.0f;
            ASSERT_TRUE( moved.AddParameter( "Offset", "float3", offset, 3 ) );
            moved.outputs[ "emissive" ] = Constant( moved, 0.0f, 1.0f, 0.0f );
            moved.outputs[ "worldPositionOffset" ] = moved.AddParameterNode( "Offset" );
            TBinding* binding = materials.Add( moved );
            ASSERT_TRUE( GUCEF_NULL != binding );
            scene.AddItem( materials.GetName(), Ogre::Vector3( -1.5f, 1.2f, 0.5f ), 0.6f );

            // the right half is cut away, by a texture that is 1 and the UV
            TGraph masked;
            masked.shadingModel = "unlit";
            masked.blend = "masked";
            masked.twoSided = true;
            ASSERT_TRUE( masked.AddTexture( "Known", "2d", false ) );
            const Int32 uv = Input( masked, "texCoord" );
            const Int32 alpha = Swizzle( masked, Op( masked, "sample2d", masked.AddTextureNode( "Known" ), uv ), "w" );
            masked.outputs[ "opacityMask" ] = Op( masked, "mul", alpha, Op( masked, "step", Swizzle( masked, uv, "x" ), Constant( masked, 0.5f ) ) );
            masked.outputs[ "emissive" ] = Constant( masked, 0.0f, 0.0f, 1.0f );
            ASSERT_TRUE( GUCEF_NULL != materials.Add( masked, MakeMaterialTestTexture( "GraphMask", 255, 255, 255, 255 ) ) );
            scene.AddItem( materials.GetName(), Ogre::Vector3( 0.0f, -0.8f, 0.5f ), 1.2f );

            // the shadows are 0.5 below the objects
            scene.AddLight( Ogre::Light::LT_DIRECTIONAL, Ogre::Vector3::ZERO, Ogre::Vector3( 0.0f, -2.0f, -1.0f ), 5.0f );
            scene.Draw();
            const Int32 lit = scene.Byte( 2.0f, 0.5f, 0 );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Material graph tests on " << renderer << ": the ground is " << lit << ", the shadows " << scene.Byte( -0.5f, 0.2f, 0 ) << " and " << scene.Byte( -0.3f, -1.9f, 0 ) );
            ASSERT_TRUE( lit > 80 );
            ASSERT_TRUE( scene.Is( -0.55f, 1.3f, 0, 255, 0 ) && scene.Byte( -1.6f, 1.3f, 0 ) > 80 );
            ASSERT_TRUE( scene.Byte( -0.5f, 0.2f, 0 ) < 10 && scene.Byte( -1.5f, 0.2f, 0 ) > 80 );
            ASSERT_TRUE( scene.Is( -0.3f, -0.8f, 0, 0, 255 ) && scene.Byte( 0.3f, -0.6f, 0 ) > 80 );
            ASSERT_TRUE( scene.Byte( -0.3f, -1.9f, 0 ) < 10 && scene.Byte( 0.3f, -1.9f, 0 ) > 80 );

            // the parameter moves the shadow as well
            const Float32 back[ 3 ] = { 0.0f, 0.0f, 0.0f };
            const UInt32 count = hlms->GetShaderCount();
            ASSERT_TRUE( binding->SetParameter( "Offset", back, 3 ) );
            scene.Draw();
            ASSERT_TRUE( scene.Is( -1.6f, 1.3f, 0, 255, 0 ) && scene.Byte( -1.5f, 0.2f, 0 ) < 10 && scene.Byte( -0.5f, 0.2f, 0 ) > 80 );
            ASSERT_TRUE( count == hlms->GetShaderCount() );

            CMaterialTestPbs::TTextVector texts;
            const char* const languages[ 2 ] = { "hlsl", "metal" };
            for ( UInt32 l=0; l<2; ++l )
            {
                hlms->MakeTextsOfLanguage( languages[ l ], texts );
                UInt32 found = 0;
                for ( size_t i=0; i<texts.size(); ++i )
                {
                    ASSERT_TRUE( texts[ i ].HasSubstr( "@insertpiece" ) < 0 && texts[ i ].HasSubstr( "@property" ) < 0 && texts[ i ].HasSubstr( "@value" ) < 0 );
                    found += texts[ i ].HasSubstr( "gucefSurfaceOpacityMask" ) >= 0 || texts[ i ].HasSubstr( "gucefOffset" ) >= 0 ? 1 : 0;
                }
                ASSERT_TRUE( found >= 4 );
            }
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

/** A pass for the normals and the roughness, and one that lights the surfaces with them */
const char* const PrepassScript =
    "compositor_node GraphTestPrepassNode\n{\n    in 0 picture\n"
    "    texture normals target_width target_height PFG_R10G10B10A2_UNORM\n    texture shadowRoughness target_width target_height PFG_RG16_UNORM\n    texture depths target_width target_height PFG_D32_FLOAT\n"
    "    rtv both\n    {\n        colour normals shadowRoughness\n        depth depths\n    }\n"
    "    rtv lit\n    {\n        colour picture\n        depth depths\n    }\n"
    "    target both\n    {\n        pass render_scene\n        {\n            load\n            {\n                all clear\n                clear_colour 1 1 1 1\n            }\n            overlays off\n            is_prepass on\n        }\n    }\n"
    "    target lit\n    {\n        pass render_scene\n        {\n            load\n            {\n                colour clear\n                clear_colour 0 0 0 1\n            }\n            overlays off\n"
    "            use_prepass normals shadowRoughness depths\n            lod_update_list false\n        }\n    }\n}\n"
    "workspace GraphTestPrepassWorkspace\n{\n    connect_output GraphTestPrepassNode 0\n}\n";

void
TestPrepass( const char* renderer )
{GUCEF_TRACE;

    // Metal draws nothing in the pass that lights with the prepass when the depth of the first pass is both
    // the depth buffer of that pass and bound for reading: the textures of the prepass hold the right values
    // and the pass issues its draws, the picture stays empty. The cause is not known.
    if ( Ogre::String( renderer ).find( "Metal" ) != Ogre::String::npos )
    {
        GUCEF_TESTFW_TESTCASE( "Material graphs: with a prepass the picture is that of one pass, with normals and a mask from the graph" )
        GUCEF_TESTFW_SKIP( "the render system draws nothing in the pass that uses the prepass" );
        GUCEF_TESTFW_TESTCASE_END
        return;
    }

    GUCEF_TESTFW_TESTCASE( "Material graphs: with a prepass the picture is that of one pass, with normals and a mask from the graph" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            Ogre::DataStreamPtr script( OGRE_NEW Ogre::MemoryDataStream( "GraphTestPrepass", const_cast< char* >( PrepassScript ), strlen( PrepassScript ), false, true ) );
            Ogre::ScriptCompilerManager::getSingleton().parseScript( script, Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
            Int32 bytes[ 2 ][ 4 ];
            for ( UInt32 withPrepass=0; withPrepass<2; ++withPrepass )
            {
                CGraphTestMaterials materials( *hlms );
                CMaterialTestScene scene( false, 1 == withPrepass ? "GraphTestPrepassWorkspace" : GUCEF_NULL );
                for ( UInt32 i=0; i<3; ++i )
                {
                    TGraph graph;
                    graph.outputs[ "baseColor" ] = Constant( graph, 0.8f, 0.6f, 0.4f );
                    graph.outputs[ "roughness" ] = Constant( graph, 0.5f );
                    graph.outputs[ "normal" ] = 1 == i ? Constant( graph, 0.0f, 0.6f, 0.8f ) : Constant( graph, 0.6f, 0.0f, 0.8f );
                    graph.tangentSpaceNormal = 0 == i;
                    if ( 2 == i )
                    {
                        graph.blend = "masked";
                        graph.outputs[ "opacityMask" ] = Op( graph, "step", Swizzle( graph, Input( graph, "texCoord" ), "x" ), Constant( graph, 0.5f ) );
                    }
                    ASSERT_TRUE( GUCEF_NULL != materials.Add( graph ) );
                    scene.AddItem( materials.GetName(), Ogre::Vector3( -1.5f + 1.5f * (Ogre::Real) i, 0.0f, 0.0f ), 1.0f );
                }
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, Ogre::Vector3::ZERO, Ogre::Vector3( -0.3f, -0.5f, -1.0f ), 3.0f );
                scene.Draw();
                const Ogre::Real places[ 4 ] = { -1.5f, 0.0f, 1.2f, 1.8f };
                for ( UInt32 i=0; i<4; ++i )
                    bytes[ withPrepass ][ i ] = scene.Byte( places[ i ], 0.0f, 0 );
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Material graph tests on " << renderer << ": in one pass " << bytes[ 0 ][ 0 ] << "," << bytes[ 0 ][ 1 ] << "," << bytes[ 0 ][ 2 ] << "," << bytes[ 0 ][ 3 ]
                << ", with a prepass " << bytes[ 1 ][ 0 ] << "," << bytes[ 1 ][ 1 ] << "," << bytes[ 1 ][ 2 ] << "," << bytes[ 1 ][ 3 ] );
            for ( UInt32 i=0; i<4; ++i )
                ASSERT_TRUE( abs( bytes[ 0 ][ i ] - bytes[ 1 ][ i ] ) <= 2 );
            CMaterialTestPbs::TTextVector texts;
            hlms->GetTexts( texts );
            UInt32 readers = 0, writers = 0;
            for ( size_t i=0; i<texts.size(); ++i )
            {
                readers += texts[ i ].HasSubstr( "gBuf_normals" ) >= 0 ? 1 : 0;
                writers += texts[ i ].HasSubstr( "outShadowRoughness" ) >= 0 ? 1 : 0;
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Material graph tests on " << renderer << ": " << readers << " shaders read the prepass, " << writers << " write it" );
            ASSERT_TRUE( 3 == readers && 3 == writers );
            ASSERT_TRUE( bytes[ 0 ][ 0 ] > 50 && bytes[ 0 ][ 1 ] > 50 && bytes[ 0 ][ 2 ] > 50 && bytes[ 0 ][ 3 ] < 5 );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

/** Adds a linear track over 2 seconds of a component of a factor of a material */
void
AddFactorTrack( SFX::CLevelSequenceDefinition& sequence, const char* material, const char* factor, UInt32 component, Float32 from, Float32 to )
{GUCEF_TRACE;

    SFX::CLevelSequenceDefinition::SMaterialTrack track;
    track.material = material;
    track.parameter = factor;
    track.component = component;
    track.keys.resize( 2 );
    track.keys[ 0 ].value = from;
    track.keys[ 1 ].time = 2.0f;
    track.keys[ 1 ].value = to;
    sequence.m_materials.push_back( track );
}

/*-------------------------------------------------------------------------*/

/** The colour and the brightness of a datablock before the tracks of TestPlainValueTracks() (0) or halfway them (1) */
void
SetPlainValues( Ogre::HlmsPbsDatablock& datablock, UInt32 state )
{GUCEF_TRACE;

    datablock.setWorkflow( Ogre::HlmsPbsDatablock::MetallicWorkflow );
    datablock.setDiffuse( 0 == state ? Ogre::Vector3::UNIT_SCALE : Ogre::Vector3( 0.6f, 0.3f, 0.1f ) );
    datablock.setEmissive( 0 == state ? Ogre::Vector3::ZERO : Ogre::Vector3( 0.0f, 0.1f, 0.2f ) );
    datablock.setMetalness( 0 == state ? 0.0f : 0.5f );
    datablock.setRoughness( 0 == state ? 1.0f : 0.4f );
    datablock.setTransparency( 0 == state ? 1.0f : 0.5f, Ogre::HlmsPbsDatablock::Fade );
}

/*-------------------------------------------------------------------------*/

void
TestPlainValueTracks( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material tracks: a sequence moves the factors of datablocks without a graph to the picture of datablocks that have them, and puts them back" )
        try
        {
            CMaterialTestPbs::Register( true );
            const char* const names[ 3 ] = { "pluginglueOGRENEXT_TestApp/TrackLit", "pluginglueOGRENEXT_TestApp/TrackUnlit", "pluginglueOGRENEXT_TestApp/TrackReflectance" };
            const char* const wanted[ 2 ] = { "pluginglueOGRENEXT_TestApp/TrackLitAfter", "pluginglueOGRENEXT_TestApp/TrackUnlitAfter" };
            Ogre::Hlms* unlit = Ogre::Root::getSingleton().getHlmsManager()->getHlms( Ogre::HLMS_UNLIT );
            SetPlainValues( *MakeMaterialTestDatablock( names[ 0 ], Ogre::Vector3::UNIT_SCALE ), 0 );
            SetPlainValues( *MakeMaterialTestDatablock( wanted[ 0 ], Ogre::Vector3::UNIT_SCALE ), 1 );
            MakeMaterialTestDatablock( names[ 2 ], Ogre::Vector3::UNIT_SCALE )->setWorkflow( Ogre::HlmsPbsDatablock::SpecularWorkflow );
            Ogre::HlmsUnlitDatablock* unlits[ 2 ];
            for ( UInt32 i=0; i<2; ++i )
                unlits[ i ] = static_cast< Ogre::HlmsUnlitDatablock* >( unlit->createDatablock( 0 == i ? names[ 1 ] : wanted[ 1 ], 0 == i ? names[ 1 ] : wanted[ 1 ], Ogre::HlmsMacroblock(), Ogre::HlmsBlendblock(), Ogre::HlmsParamVec() ) );
            unlits[ 1 ]->setUseColour( true );
            unlits[ 1 ]->setColour( Ogre::ColourValue( 0.6f, 0.3f, 0.1f, 1.0f ) );
            {
                CMaterialTestScene scene( false );
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, Ogre::Vector3( 0.0f, 0.0f, 5.0f ), Ogre::Vector3( 0.0f, -0.4f, -1.0f ).normalisedCopy(), 2.0f );
                // mirrored in the plane of the eye and the light
                scene.AddItem( names[ 0 ], Ogre::Vector3( -1.0f, 1.0f, 0.0f ), 1.0f );
                scene.AddItem( wanted[ 0 ], Ogre::Vector3( 1.0f, 1.0f, 0.0f ), 1.0f );
                scene.AddItem( names[ 1 ], Ogre::Vector3( -1.0f, -1.0f, 0.0f ), 1.0f );
                scene.AddItem( wanted[ 1 ], Ogre::Vector3( 1.0f, -1.0f, 0.0f ), 1.0f );
                SFX::CLevelSequenceDefinition sequence;
                sequence.m_end = 2.0f;
                sequence.m_restoreState = true;
                for ( UInt32 m=0; m<3; ++m )
                {
                    AddFactorTrack( sequence, names[ m ], "baseColorFactor", 0, 1.0f, 0.2f );
                    AddFactorTrack( sequence, names[ m ], "baseColorFactor", 1, 0.6f, 0.0f );
                    AddFactorTrack( sequence, names[ m ], "baseColorFactor", 2, 0.2f, 0.0f );
                    AddFactorTrack( sequence, names[ m ], "emissiveFactor", 1, 0.0f, 0.2f );
                    AddFactorTrack( sequence, names[ m ], "emissiveFactor", 2, 0.0f, 0.4f );
                    AddFactorTrack( sequence, names[ m ], "metallicFactor", 0, 0.0f, 1.0f );
                    AddFactorTrack( sequence, names[ m ], "roughnessFactor", 0, 0.0f, 0.8f );
                }
                AddFactorTrack( sequence, names[ 0 ], "baseColorFactor", 3, 1.0f, 0.0f );
                scene.Draw();
                Int32 before[ 2 ][ 3 ];
                for ( UInt32 c=0; c<3; ++c )
                {
                    before[ 0 ][ c ] = scene.Byte( -1.0f, 1.0f, c );
                    before[ 1 ][ c ] = scene.Byte( -1.0f, -1.0f, c );
                }
                ASSERT_FALSE( scene.Is( -1.0f, 1.0f, scene.Byte( 1.0f, 1.0f, 0 ), scene.Byte( 1.0f, 1.0f, 1 ), scene.Byte( 1.0f, 1.0f, 2 ), 10 ) );
                ASSERT_FALSE( scene.Is( -1.0f, -1.0f, scene.Byte( 1.0f, -1.0f, 0 ), scene.Byte( 1.0f, -1.0f, 1 ), scene.Byte( 1.0f, -1.0f, 2 ), 10 ) );
                PLUGINGLUE::OGRENEXT::CLevelSequencePlayer player;
                // an Unlit has the base colour alone, the workflow with a specular colour no metal
                ASSERT_TRUE( player.Bind( *scene.GetSceneManager(), sequence, "" ) && 8 + 3 + 6 == player.GetResolvedCount() && 4 + 1 == player.GetUnresolvedNames().size() );
                ASSERT_TRUE( player.Play() && player.Update( 1.0f ) );
                scene.Draw();
                ASSERT_TRUE( scene.Is( -1.0f, 1.0f, scene.Byte( 1.0f, 1.0f, 0 ), scene.Byte( 1.0f, 1.0f, 1 ), scene.Byte( 1.0f, 1.0f, 2 ), 2 ) );
                ASSERT_TRUE( scene.Is( -1.0f, -1.0f, scene.Byte( 1.0f, -1.0f, 0 ), scene.Byte( 1.0f, -1.0f, 1 ), scene.Byte( 1.0f, -1.0f, 2 ), 1 ) );
                player.Stop();
                scene.Draw();
                ASSERT_TRUE( scene.Is( -1.0f, 1.0f, before[ 0 ][ 0 ], before[ 0 ][ 1 ], before[ 0 ][ 2 ], 1 ) );
                ASSERT_TRUE( scene.Is( -1.0f, -1.0f, before[ 1 ][ 0 ], before[ 1 ][ 1 ], before[ 1 ][ 2 ], 1 ) );
            }
            for ( UInt32 i=0; i<2; ++i )
                unlit->destroyDatablock( 0 == i ? names[ 1 ] : wanted[ 1 ] );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestMaterialFile( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material graphs: a material file names a graph, its parameters and textures, and is written with them; a graph that is not there leaves the material without one" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            Ogre::HlmsManager* manager = Ogre::Root::getSingleton().getHlmsManager();
            const char* const group = "OgreNextMaterialGraphs";
            const char* const mount = "/ogn_material_graphs";
            const char* const archive = "ogn_material_graphs";
            const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
            TGraph graph;
            graph.shadingModel = "unlit";
            ASSERT_TRUE( graph.AddParameter( "Tint", "float3", white, 3 ) );
            ASSERT_TRUE( graph.AddTexture( "Known", "2d", false ) );
            const Int32 sample = Op( graph, "sample2d", graph.AddTextureNode( "Known" ), Input( graph, "texCoord" ) );
            const Int32 level = graph.AddCollectionNode( graph.AddCollection( "world.gupmpc", "Level", "float" ) );
            graph.outputs[ "emissive" ] = Op( graph, "mul", Op( graph, "mul", Swizzle( graph, sample, "xyz" ), graph.AddParameterNode( "Tint" ) ), level );
            const Float32 one = 1.0f;
            // before there is a material that reads it
            hlms->GetGraphMaterials().SetCollectionValue( "world.gupmpc", "Level", &one, 1 );
            CORE::CDataNode document;
            CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
            ASSERT_TRUE( LoadJsonCodec() && CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) && graph.Serialize( document ) );

            const CORE::CString dir = MakeCleanTestDir( "materialgraphs" );
            const char* const material = "{ \"pbs\" : { \"FromFile\" : { \"gucef\" : { \"graph\" : \"stone.gupmatgraph.json\", \"parameters\" : { \"Tint\" : [ 1, 0.5, 0.25 ] }, \"textures\" : { \"Known\" : \"stone.oitd\" } } }, "
                                                     "\"Lost\" : { \"gucef\" : { \"graph\" : \"gone.gupmatgraph.json\" } } } }";
            ASSERT_TRUE( codec->StoreDataTree( &document, dir + "/stone.gupmatgraph.json" ) && WriteTestFile( dir + "/stone.material.json", material ) );
            {
                // a picture of one colour in the format of OgreNext, which needs no codec plugin
                Ogre::Image2 picture;
                picture.createEmptyImage( 2, 2, 1, Ogre::TextureTypes::Type2D, Ogre::PFG_RGBA8_UNORM );
                for ( UInt32 i=0; i<4; ++i )
                {
                    UInt8* texel = static_cast< UInt8* >( picture.getData( 0 ).at( i % 2, i / 2, 0 ) );
                    texel[ 0 ] = 64;
                    texel[ 1 ] = 128;
                    texel[ 2 ] = 192;
                    texel[ 3 ] = 255;
                }
                picture.save( ( dir + "/stone.oitd" ).C_String(), 0, 1 );
            }
            ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().AddRoot( dir, archive, false, false, mount ) );
            Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
            groups.addResourceLocation( mount, "GucefVFS", group );
            groups.initialiseResourceGroup( group, false );     // reads the material file

            Ogre::HlmsDatablock* datablock = hlms->getDatablock( "FromFile" );
            ASSERT_TRUE( GUCEF_NULL != datablock && GUCEF_NULL != hlms->GetGraphMaterials().GetBinding( *datablock ) );
            Ogre::HlmsDatablock* lost = hlms->getDatablock( "Lost" );
            ASSERT_TRUE( GUCEF_NULL != lost && GUCEF_NULL == hlms->GetGraphMaterials().GetBinding( *lost ) && GUCEF_NULL == hlms->GetMaterialExtension( *lost ) );
            Ogre::String text;
            {
                CMaterialTestScene scene( false );
                scene.AddItem( "FromFile", Ogre::Vector3::ZERO, 1.0f );
                Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->waitForStreamingCompletion();
                scene.Draw();
                ASSERT_TRUE( scene.Is( 0.0f, 0.0f, 64, 64, 48 ) );

                // a level sequence moves the red of the tint and the entry of the collection, and puts both back
                SFX::CLevelSequenceDefinition sequence;
                sequence.m_end = 2.0f;
                sequence.m_restoreState = true;
                SFX::CLevelSequenceDefinition::SMaterialTrack track;
                track.keys.resize( 2 );
                track.material = "FromFile";
                track.parameter = "Tint";
                track.keys[ 0 ].value = 1.0f;
                track.keys[ 1 ].time = 2.0f;
                sequence.m_materials.push_back( track );
                track.material.Clear();
                track.collection = "world.gupmpc";
                track.parameter = "Level";
                sequence.m_materials.push_back( track );
                track.parameter = "None";
                sequence.m_materials.push_back( track );
                PLUGINGLUE::OGRENEXT::CLevelSequencePlayer player;
                ASSERT_TRUE( player.Bind( *scene.GetSceneManager(), sequence, "" ) && 2 == player.GetResolvedCount() && 1 == player.GetUnresolvedNames().size() );
                ASSERT_TRUE( player.Play() && player.Update( 1.0f ) );
                const UInt32 shaders = hlms->GetShaderCount();
                scene.Draw();
                ASSERT_TRUE( scene.Is( 0.0f, 0.0f, 16, 32, 24 ) && shaders == hlms->GetShaderCount() );
                player.Stop();
                scene.Draw();
                ASSERT_TRUE( scene.Is( 0.0f, 0.0f, 64, 64, 48 ) );
                Ogre::HlmsJson json( manager, GUCEF_NULL );
                json.saveMaterials( hlms, text, "" );
            }
            ASSERT_TRUE( Ogre::String::npos != text.find( "\"gucef\" : {\"graph\":\"stone.gupmatgraph.json\"" ) );

            // the written file gives the same material in another HLMS
            hlms = CMaterialTestPbs::Register( true );
            ASSERT_TRUE( GUCEF_NULL == hlms->getDatablock( "FromFile" ) && 0 == hlms->GetParameterBuffer().GetUsedSize() );
            hlms->GetGraphMaterials().SetCollectionValue( "world.gupmpc", "Level", &one, 1 );
            Ogre::HlmsJson json( manager, GUCEF_NULL );
            json.loadMaterials( "written.material.json", group, text.c_str(), "" );
            {
                CMaterialTestScene scene( false );
                scene.AddItem( "FromFile", Ogre::Vector3::ZERO, 1.0f );
                Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->waitForStreamingCompletion();
                scene.Draw();
                ASSERT_TRUE( scene.Is( 0.0f, 0.0f, 64, 64, 48 ) );
            }
            // a destroyed datablock gives its values back when the next graph is set
            hlms->destroyDatablock( "FromFile" );
            CORE::CString problem;
            Ogre::HlmsPbsDatablock* other = MakeMaterialTestDatablock( "pluginglueOGRENEXT_TestApp/GraphOther", Ogre::Vector3( 1.0f, 1.0f, 1.0f ) );
            const UInt32 used = hlms->GetParameterBuffer().GetUsedSize();
            PLUGINGLUE::OGRENEXT::COgreNextGraphMaterials::TTextureNameMap textures;
            textures[ "Known" ] = "stone.oitd";
            ASSERT_TRUE( hlms->GetGraphMaterials().SetGraph( *other, "stone.gupmatgraph.json", textures, group, problem ) );
            ASSERT_TRUE( hlms->GetParameterBuffer().GetUsedSize() == 2 && used <= 2 );
            hlms->GetGraphMaterials().RemoveGraph( *other );
            ASSERT_TRUE( GUCEF_NULL == hlms->GetMaterialExtension( *other ) && 0 == hlms->GetParameterBuffer().GetUsedSize() );
            CMaterialTestPbs::Register( true );
            groups.destroyResourceGroup( group );
            VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( archive );
        }
        END_OF_RENDERER_TESTCASE
    RemoveTestWorkDir();
    CMaterialTestPbs::Register( true );
}

/*-------------------------------------------------------------------------*/

void
TestGraphsOnRenderer( const char* renderer )
{GUCEF_TRACE;

    TestOps( renderer );
    TestInputs( renderer );
    TestParameters( renderer );
    TestSurface( renderer );
    TestBlending( renderer );
    TestTexturesAndColours( renderer );
    TestArraysAndCubes( renderer );
    TestLayerTextures( renderer );
    TestVertexTextures( renderer );
    TestParticles( renderer );
    TestShadows( renderer );
    TestPrepass( renderer );
    TestPlainValueTracks( renderer );
    TestMaterialFile( renderer );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformOgreNextMaterialGraphTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.MaterialGraphs" );

    GUCEF_TESTFW_TESTCASE( "Material graph text: equal graphs give equal text, only the values of parameters differ, and what cannot be written is refused with its node" )
        try
        {
            const Float32 one = 1.0f, two = 2.0f;
            CORE::CString problem;
            TWriter writers[ 2 ];
            for ( UInt32 i=0; i<2; ++i )
            {
                TGraph graph;
                ASSERT_TRUE( graph.AddParameter( "Level", "float", 0 == i ? &one : &two, 1 ) );
                graph.outputs[ "roughness" ] = Op( graph, "mul", graph.AddParameterNode( "Level" ), Constant( graph, 0.1f ) );
                graph.outputs[ "subsurfaceColor" ] = Constant( graph, 1.0f, 0.0f, 0.0f );
                MATERIAL::CMaterialGraphStagePlan plan;
                ASSERT_TRUE( plan.Build( graph, problem ) && writers[ i ].Write( plan, problem ) );
                ASSERT_TRUE( 1 == writers[ i ].GetValueSize() && writers[ i ].GetCasterText().IsNULLOrEmpty() );
                ASSERT_TRUE( 1 == writers[ i ].GetIgnoredOutputs().size() && "subsurfaceColor" == writers[ i ].GetIgnoredOutputs()[ 0 ] );
            }
            ASSERT_TRUE( !writers[ 0 ].GetPixelText().IsNULLOrEmpty() && writers[ 0 ].GetPixelText() == writers[ 1 ].GetPixelText() );

            const char* const refused[] = { "sceneDepth", "sceneColor", "sceneTexture", "custom" };
            for ( UInt32 i=0; i<sizeof( refused ) / sizeof( refused[ 0 ] ); ++i )
            {
                TGraph graph;
                CORE::CDataNode code;
                code.SetAttribute( "code", "return Unknown( 1 );" );
                code.SetAttribute( "outputWidth", 3 );
                const Int32 node = 0 == strcmp( "custom", refused[ i ] ) ? graph.AddNode( refused[ i ], TIds(), 3, &code ) : Input( graph, refused[ i ] );
                ASSERT_TRUE( node >= 0 );
                graph.outputs[ "emissive" ] = Swizzle( graph, node, graph.nodes[ node ].width < 3 ? "xxx" : "xyz" );
                MATERIAL::CMaterialGraphStagePlan plan;
                TWriter writer;
                problem.Clear();
                ASSERT_TRUE( plan.Build( graph, problem ) );
                ASSERT_FALSE( writer.Write( plan, problem ) );
                ASSERT_TRUE( 1 == writer.GetRefusedNodes().size() && writer.GetRefusedNodes()[ 0 ].HasSubstr( refused[ i ] ) >= 0 && problem.HasSubstr( refused[ i ] ) >= 0 );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    RunOnMaterialTestRenderers( "Material graph tests", TestGraphsOnRenderer );
}

/*-------------------------------------------------------------------------*/
