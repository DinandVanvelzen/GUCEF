/*
 *  animpluginOGRENEXT_TestApp: tests of the GUCEF plugin joining gucefANIMATION and Ogre-Next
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

#include <math.h>
#include <algorithm>

#include "OgreCamera.h"
#include "OgreItem.h"
#include "OgreMesh2.h"
#include "OgreRenderSystem.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "Animation/OgreSkeletonAnimation.h"
#include "Animation/OgreSkeletonInstance.h"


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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWD_H
#include "animpluginOGRENEXT_COgreNextCrowd.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWD_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWD_H ? */

#include "TestOgreNextCrowdArticle.h"
#include "TestOgreNextCrowdStage.h"
#include "TestOgreNextCrowdMeasure.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ANIMPLUGINOGRENEXT;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 KindCount = 30;
const UInt32 WarmFrames = 120;
const UInt32 MeasuredFrames = 240;
const UInt32 LoadCount = 10000;
const UInt32 WorkerCount = 4;

typedef GUCEF::vector< Float32 >    TTimeVector;

/*-------------------------------------------------------------------------*/

Float32
GetMedian( TTimeVector& times )
{GUCEF_TRACE;

    if ( times.empty() )
        return -1.0f;
    std::sort( times.begin(), times.end() );
    return times[ times.size() / 2 ];
}

/*-------------------------------------------------------------------------*/

/** Time stamps of OpenGL around the shadow maps and the scene pass of a stage */
class CGpuTimes : public Ogre::CompositorWorkspaceListener
{
    public:

    explicit CGpuTimes( bool isOpenGl )
        : m_makeQueries( GUCEF_NULL )
        , m_queryCounter( GUCEF_NULL )
        , m_getResult( GUCEF_NULL )
        , m_depth( 0 )
        , m_frame( 0 )
        , m_isUsed( false )
        , m_shadows()
        , m_scene()
    {GUCEF_TRACE;

        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
        void* egl = isOpenGl ? CORE::LoadModuleDynamicly( CORE::CString( "libEGL.so.1" ) ) : GUCEF_NULL;
        if ( GUCEF_NULL != egl )
        {
            typedef TFunction ( *TGetFunction )( const char* );
            TGetFunction getFunction = (TGetFunction) CORE::GetFunctionAddress( egl, CORE::CString( "eglGetProcAddress" ), 4 ).funcPtr;
            if ( GUCEF_NULL != getFunction )
            {
                m_makeQueries = (TMakeQueries) getFunction( "glGenQueries" );
                m_queryCounter = (TQueryCounter) getFunction( "glQueryCounter" );
                m_getResult = (TGetResult) getFunction( "glGetQueryObjectui64v" );
            }
        }
        #endif
        m_isUsed = GUCEF_NULL != m_makeQueries && GUCEF_NULL != m_queryCounter && GUCEF_NULL != m_getResult;
        if ( m_isUsed )
            m_makeQueries( RingSize * 3, &m_queries[ 0 ][ 0 ] );
    }

    bool IsUsed( void ) const {GUCEF_TRACE; return m_isUsed;}

    void Restart( void ) {GUCEF_TRACE; m_shadows.clear(); m_scene.clear(); m_frame = 0;}

    Float32 GetShadowTime( void ) {GUCEF_TRACE; return GetMedian( m_shadows );}
    Float32 GetSceneTime( void ) {GUCEF_TRACE; return GetMedian( m_scene );}

    virtual void passEarlyPreExecute( Ogre::CompositorPass* ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        // the passes of the shadow maps run within that of the scene
        if ( 0 == m_depth++ )
        {
            if ( m_isUsed && m_frame >= RingSize )
            {
                UInt64 times[ 3 ];
                for ( UInt32 q=0; q<3; ++q )
                    m_getResult( m_queries[ m_frame % RingSize ][ q ], QueryResult, &times[ q ] );
                m_shadows.push_back( (Float32) ( (Float64) ( times[ 1 ] - times[ 0 ] ) * 1.0e-6 ) );
                m_scene.push_back( (Float32) ( (Float64) ( times[ 2 ] - times[ 1 ] ) * 1.0e-6 ) );
            }
            Mark( 0 );
        }
    }

    virtual void passSceneAfterShadowMaps( Ogre::CompositorPassScene* ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( 1 == m_depth )
            Mark( 1 );
    }

    virtual void passPosExecute( Ogre::CompositorPass* ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( 0 == --m_depth )
        {
            Mark( 2 );
            ++m_frame;
        }
    }

    private:

    typedef void ( *TFunction )( void );
    typedef void ( *TMakeQueries )( Int32, UInt32* );
    typedef void ( *TQueryCounter )( UInt32, UInt32 );
    typedef void ( *TGetResult )( UInt32, UInt32, UInt64* );

    static const UInt32 RingSize = 8;
    static const UInt32 QueryResult = 0x8866;
    static const UInt32 TimeStamp = 0x8E28;

    void Mark( UInt32 query )
    {GUCEF_TRACE;

        if ( m_isUsed )
            m_queryCounter( m_queries[ m_frame % RingSize ][ query ], TimeStamp );
    }

    private:

    TMakeQueries m_makeQueries;
    TQueryCounter m_queryCounter;
    TGetResult m_getResult;
    UInt32 m_queries[ RingSize ][ 3 ];
    UInt32 m_depth;
    UInt32 m_frame;
    bool m_isUsed;
    TTimeVector m_shadows;
    TTimeVector m_scene;
};

const UInt32 CGpuTimes::RingSize;

/*-------------------------------------------------------------------------*/

/** What the characters of a measurement are */
enum EForm
{
    FORM_NONE = 0,
    FORM_SKELETON_NEAREST,      /**< items with skeletons and the nearest level only */
    FORM_SKELETON,              /**< items with skeletons and the levels of detail */
    FORM_CROWD,
    FORM_COUNT
};

const char* const FormNames[ FORM_COUNT ] = { "empty", "skeleton items, nearest level", "skeleton items, levels", "crowd" };

/*-------------------------------------------------------------------------*/

/** Characters on a grid that walk in small circles */
class CWalkers
{
    public:

    CWalkers( CCrowdStage& stage, CCrowdArticle* articles, EForm form, UInt32 count )
        : m_stage( stage )
        , m_form( form )
        , m_crowd( stage.GetSceneManager() )
        , m_characters()
        , m_items()
        , m_nodes()
        , m_animations()
        , m_count( FORM_NONE == form ? 0 : count )
        , m_time( 0.0f )
    {GUCEF_TRACE;

        UInt32 sets[ KindCount ];
        for ( UInt32 k=0; FORM_CROWD == form && k<KindCount; ++k )
        {
            CCrowdClipBaker baker( articles[ k ].GetDefinition() );
            articles[ k ].AddClips( baker );
            CORE::CString problem;
            sets[ k ] = m_crowd.AddMeshSet( "kind", COgreNextCrowd::TLevelVector( 1, COgreNextCrowdMesh::CLevel( articles[ k ].GetMesh(), 0.0f ) ), COgreNextCrowd::TDatablockVector(), baker, problem );
            if ( COgreNextCrowd::None == sets[ k ] )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Crowd measurements: " << problem );
        }
        for ( UInt32 c=0; c<m_count; ++c )
        {
            const UInt32 clip = c % CCrowdArticle::ClipCount;
            if ( FORM_CROWD == form )
            {
                m_characters.push_back( m_crowd.AddCharacter( sets[ c % KindCount ] ) );
                m_crowd.Play( m_characters.back(), clip, 1.0f, 0.0f );
                continue;
            }
            Ogre::Item* item = stage.GetSceneManager().createItem( articles[ c % KindCount ].GetMesh() );
            Ogre::SceneNode* node = stage.GetSceneManager().getRootSceneNode()->createChildSceneNode();
            node->attachObject( item );
            m_items.push_back( item );
            m_nodes.push_back( node );
            Ogre::SkeletonAnimation* animation = item->getSkeletonInstance()->getAnimation( CCrowdArticle::GetClipName( clip ) );
            animation->setEnabled( true );
            animation->setLoop( true );
            animation->setTime( fmodf( (Float32) c * 0.618f, 1.0f ) * CCrowdArticle::GetClipDuration( clip ) );
            m_animations.push_back( animation );
        }
    }

    ~CWalkers()
    {GUCEF_TRACE;

        for ( size_t i=0; i<m_items.size(); ++i )
        {
            m_stage.GetSceneManager().destroyItem( m_items[ i ] );
            m_stage.GetSceneManager().destroySceneNode( m_nodes[ i ] );
        }
    }

    void Update( Float32 seconds )
    {GUCEF_TRACE;

        m_time += seconds;
        const UInt32 columns = (UInt32) ceilf( sqrtf( (Float32) m_count * 1.4f ) );
        for ( UInt32 c=0; c<m_count; ++c )
        {
            // 1.4 units apart
            const Float32 turn = m_time + (Float32) c;
            const Ogre::Vector3 position( ( (Float32) ( c % columns ) - 0.5f * (Float32) columns ) * 1.4f + 0.3f * cosf( turn ), 0.0f,
                                          ( (Float32) ( c / columns ) - 0.5f * (Float32) ( m_count / columns ) ) * 1.4f + 0.3f * sinf( turn ) );
            const Ogre::Quaternion orientation( Ogre::Radian( -turn ), Ogre::Vector3::UNIT_Y );
            if ( FORM_CROWD == m_form )
                m_crowd.SetTransform( m_characters[ c ], position, orientation );
            else
            {
                m_nodes[ c ]->setPosition( position );
                m_nodes[ c ]->setOrientation( orientation );
                m_animations[ c ]->addTime( seconds );
            }
        }
        // some of them change their clips
        for ( UInt32 c=(UInt32) ( m_time * 60.0f ) % 97; FORM_CROWD == m_form && c<m_count; c+=97 )
            m_crowd.Play( m_characters[ c ], ( m_crowd.GetClip( m_characters[ c ] ) + 1 ) % CCrowdArticle::ClipCount, 1.0f, 0.2f );
        m_crowd.Update( seconds );
    }

    private:

    CWalkers( const CWalkers& src );              /**< not implemented */
    CWalkers& operator=( const CWalkers& src );   /**< not implemented */

    CCrowdStage& m_stage;
    EForm m_form;
    COgreNextCrowd m_crowd;
    GUCEF::vector< UInt32 > m_characters;
    GUCEF::vector< Ogre::Item* > m_items;
    GUCEF::vector< Ogre::SceneNode* > m_nodes;
    GUCEF::vector< Ogre::SkeletonAnimation* > m_animations;
    UInt32 m_count;
    Float32 m_time;
};

/*-------------------------------------------------------------------------*/

/**
 *  Measures the times of the processor, or with 'isLoaded' those of the graphics card. For these another stage has to be drawn before: a card that has nothing left to do waits for the
 *  processor within the passes, and the time stamps would count the waiting
 */
void
Measure( const char* renderer, bool isLoaded, CCrowdStage& stage, CGpuTimes& times, CCrowdArticle* articles, EForm form, UInt32 count, Float32 distance )
{GUCEF_TRACE;

    CWalkers walkers( stage, articles, form, count );
    stage.Look( Ogre::Vector3::ZERO, distance, 55.0f );
    stage.GetCamera().setNearClipDistance( distance > 31.0f ? distance - 30.0f : 1.0f );
    TTimeVector updateTimes, frameTimes;
    updateTimes.reserve( MeasuredFrames );
    frameTimes.reserve( MeasuredFrames );
    Ogre::RenderSystem& renderSystem = *Ogre::Root::getSingleton().getRenderSystem();
    for ( UInt32 f=0; f<WarmFrames+MeasuredFrames; ++f )
    {
        if ( WarmFrames == f )
        {
            times.Restart();
            renderSystem.setMetricsRecordingEnabled( true );
        }
        const UInt64 start = MT::PrecisionTickCount();
        walkers.Update( 1.0f / 60.0f );
        const UInt64 updated = MT::PrecisionTickCount();
        stage.Draw( false );
        const UInt64 drawn = MT::PrecisionTickCount();
        if ( f >= WarmFrames )
        {
            updateTimes.push_back( (Float32) MT::PrecisionTimerTicksToMs( updated - start ) );
            frameTimes.push_back( (Float32) MT::PrecisionTimerTicksToMs( drawn - updated ) );
        }
    }
    const Ogre::RenderingMetrics metrics = renderSystem.getMetrics();
    renderSystem.setMetricsRecordingEnabled( false );
    const CORE::CString what = CORE::CString( "Crowd measurement: | " ) + renderer + " | " + FormNames[ form ] + " | " + CORE::ToString( count ) + " | " + CORE::ToString( (UInt32) distance ) + " | ";
    if ( isLoaded )
    {
        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, what << "graphics card: shadow maps " << times.GetShadowTime() << " | scene " << times.GetSceneTime() << " |" );
        return;
    }
    const Float32 update = GetMedian( updateTimes ), frame = GetMedian( frameTimes );
    GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, what << "processor: update " << update << " | frame " << frame << " | draws " << (UInt64) metrics.mDrawCount << " | instances " << (UInt64) metrics.mInstanceCount
        << " | triangles " << (UInt64) metrics.mFaceCount << " |" );
    stage.Draw();
    stage.Save( CORE::CString( "measure_" ) + renderer + "_" + CORE::ToString( (UInt32) form ) + "_" + CORE::ToString( count ) + "_" + CORE::ToString( (UInt32) distance ) );
}

/*-------------------------------------------------------------------------*/

/** All forms, numbers and distances */
void
MeasureAll( const char* renderer, bool isLoaded, CCrowdStage& stage, CGpuTimes& times, CCrowdArticle* articles, CCrowdArticle* nearest )
{GUCEF_TRACE;

    const UInt32 distances[ 3 ] = { 25, 60, 200 };
    const UInt32 counts[ 3 ] = { 500, 2000, 4000 };
    for ( UInt32 d=0; d<3; ++d )
    {
        Measure( renderer, isLoaded, stage, times, articles, FORM_NONE, 0, (Float32) distances[ d ] );
        for ( UInt32 n=0; n<3; ++n )
            for ( UInt32 f=FORM_NONE+1; f<FORM_COUNT; ++f )
                Measure( renderer, isLoaded, stage, times, FORM_SKELETON_NEAREST == f ? nearest : articles, (EForm) f, counts[ n ], (Float32) distances[ d ] );
    }
}

/*-------------------------------------------------------------------------*/

void
RunMeasurements( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_PERF_TESTCASE( "Crowd measurements: 500, 2000 and 4000 characters" )
        try
        {
            const bool isOpenGl = CORE::CString( "OpenGL" ) == renderer;
            CGpuTimes times( isOpenGl );
            CCrowdArticle* articles = GUCEF_NEW CCrowdArticle[ KindCount ];
            CCrowdArticle* nearest = GUCEF_NEW CCrowdArticle[ KindCount ];
            for ( UInt32 k=0; k<KindCount; ++k )
            {
                ASSERT_TRUE( articles[ k ].Create( k ) );
                ASSERT_TRUE( nearest[ k ].Create( k, 0, 0 ) );
            }
            {
                CCrowdStage stage( 2560, 1440, true, WorkerCount, &times );
                MeasureAll( renderer, false, stage, times, articles, nearest );
            }
            if ( times.IsUsed() )
            {
                CCrowdStage load( 2560, 1440, false, WorkerCount );
                load.Look( Ogre::Vector3::ZERO, 200.0f, 55.0f );
                for ( UInt32 c=0; c<LoadCount; ++c )
                {
                    Ogre::SceneNode* node = load.GetSceneManager().getRootSceneNode( Ogre::SCENE_STATIC )->createChildSceneNode( Ogre::SCENE_STATIC );
                    node->setPosition( ( (Float32) ( c % 100 ) - 49.5f ) * 1.2f, 0.0f, ( (Float32) ( c / 100 ) - 0.005f * (Float32) LoadCount ) * 1.2f );
                    node->attachObject( load.GetSceneManager().createItem( nearest[ 0 ].GetMesh(), Ogre::SCENE_STATIC ) );
                }
                CCrowdStage stage( 2560, 1440, true, WorkerCount, &times );
                MeasureAll( renderer, true, stage, times, articles, nearest );
            }
            GUCEF_DELETE[] articles;
            GUCEF_DELETE[] nearest;
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Crowd measurements: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextCrowdMeasurements( void )
{GUCEF_TRACE;

    RunOnCrowdRenderers( "Crowd measurements", &RunMeasurements, GUCEF_TESTFW_PERFORMANCE | GUCEF_TESTFW_LONG_RUNNING );
}

/*-------------------------------------------------------------------------*/
