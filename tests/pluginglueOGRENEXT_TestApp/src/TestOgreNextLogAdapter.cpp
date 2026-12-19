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

#include "OgreLogManager.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_COGRELOGLEVELMAPPER_H
#include "pluginglueOGRECOMMON_COgreLogLevelMapper.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_COGRELOGLEVELMAPPER_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_COGRELOGLEVELMAPPER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLOGADAPTER_H
#include "pluginglueOGRENEXT_COgreNextLogAdapter.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLOGADAPTER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLOGADAPTER_H ? */

#include "TestOgreNextSupport.h"
#include "TestOgreNextLogAdapter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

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

/** Keeps the type, level and text of every message that is logged while it exists */
class CRecordingLogger : public CORE::CILogger
{
    public:

    /** Plain data of one recorded message, filled member by member, no behaviour */
    struct SRecord
    {
        CORE::TLogMsgType type;
        Int32 level;
        CORE::CString text;
    };
    typedef GUCEF::vector< SRecord > TRecordVector;

    CRecordingLogger( void ) : CORE::CILogger(), m_records(), m_lock()
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( this );
    }

    virtual ~CRecordingLogger() GUCEF_VIRTUAL_OVERRIDE
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().RemoveLogger( this );
    }

    /** The records of the messages that contain the text, once the logs on their way are delivered */
    TRecordVector Find( const CORE::CString& text )
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().FlushLogs();
        MT::CScopeMutex lock( m_lock );
        TRecordVector found;
        for ( UInt32 i=0; i<(UInt32) m_records.size(); ++i )
        {
            if ( m_records[ i ].text.HasSubstr( text, true ) >= 0 )
                found.push_back( m_records[ i ] );
        }
        return found;
    }

    virtual void Log( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CString& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex lock( m_lock );
        SRecord record;
        record.type = logMsgType;
        record.level = logLevel;
        record.text = logMessage;
        m_records.push_back( record );
    }

    virtual void Log( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CVariantStream& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        Log( logMsgType, logLevel, logMessage.ToString(), threadId, timestamp );
    }

    virtual void LogWithoutFormatting( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CString& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        Log( logMsgType, logLevel, logMessage, threadId, timestamp );
    }

    virtual void LogWithoutFormatting( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CVariantStream& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        Log( logMsgType, logLevel, logMessage.ToString(), threadId, timestamp );
    }

    virtual void FlushLog( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void SetMinimalLogLevel( const Int32 logLevel ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual Int32 GetMinimalLogLevel( void ) const GUCEF_VIRTUAL_OVERRIDE { return CORE::LOGLEVEL_EVERYTHING; }

    private:

    TRecordVector m_records;
    MT::CMutex m_lock;
};

} // anonymous namespace

/*-------------------------------------------------------------------------*/

static void
TestLevelMapping( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Log adapter: the OgreNext message levels map to the expected GUCEF logs and levels" )
        try
        {
            using PLUGINGLUE::OGRENEXTCOMMON::COgreLogLevelMapper;
            COgreLogLevelMapper::TLogKind kind;
            Int32 level = 0;

            COgreLogLevelMapper::Map( Ogre::LML_TRIVIAL, kind, level );
            ASSERT_TRUE( COgreLogLevelMapper::LOGKIND_SYSTEM == kind && CORE::LOGLEVEL_BELOW_NORMAL == level );
            COgreLogLevelMapper::Map( Ogre::LML_NORMAL, kind, level );
            ASSERT_TRUE( COgreLogLevelMapper::LOGKIND_SYSTEM == kind && CORE::LOGLEVEL_NORMAL == level );
            COgreLogLevelMapper::Map( Ogre::LML_CRITICAL, kind, level );
            ASSERT_TRUE( COgreLogLevelMapper::LOGKIND_ERROR == kind && CORE::LOGLEVEL_CRITICAL == level );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestLineMacros( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Log adapter: the line macros of the shared headers name the OgreNext line, its namespaces and its log prefix" )
        try
        {
            ASSERT_TRUE( 1 == GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT );
            ASSERT_TRUE( CORE::CString( "OgreNext" ) == CORE::CString( GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAME ) );

            // the namespaces the macros open are the ones the consumers of the OgreNext line use
            typedef PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::COgreLogLevelMapper TLineMapper;
            typedef PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::COgreNextLogAdapter TLineAdapter;
            PLUGINGLUE::OGRENEXTCOMMON::COgreLogLevelMapper* mapper = static_cast< TLineMapper* >( GUCEF_NULL );
            PLUGINGLUE::OGRENEXT::COgreNextLogAdapter* adapter = static_cast< TLineAdapter* >( GUCEF_NULL );
            ASSERT_TRUE( GUCEF_NULL == mapper && GUCEF_NULL == adapter );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestAdapterOnOgreLog( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Log adapter: messages of the OgreNext log arrive in the GUCEF logs with the prefix OgreNext:, the log of the type and the level, and no file is written" )
        try
        {
            ASSERT_TRUE( GUCEF_NULL == Ogre::LogManager::getSingletonPtr() );

            // the adapter is made without a Root, as the support library does it first of all
            CRecordingLogger recorder;
            {
                PLUGINGLUE::OGRENEXT::COgreNextLogAdapter adapter;
                ASSERT_TRUE( GUCEF_NULL != Ogre::LogManager::getSingletonPtr() );
                ASSERT_TRUE( GUCEF_NULL != adapter.GetLog() );
                ASSERT_TRUE( adapter.GetLog() == Ogre::LogManager::getSingleton().getDefaultLog() );

                Ogre::LogManager& logManager = Ogre::LogManager::getSingleton();
                logManager.logMessage( "adaptertest trivial message", Ogre::LML_TRIVIAL );
                logManager.logMessage( "adaptertest normal message", Ogre::LML_NORMAL );
                logManager.logMessage( "adaptertest critical message", Ogre::LML_CRITICAL );

                CRecordingLogger::TRecordVector found = recorder.Find( "OgreNext: adaptertest trivial message" );
                ASSERT_TRUE( 1 == found.size() );
                if ( 1 == found.size() )
                    ASSERT_TRUE( CORE::LOG_SYSTEM == found[ 0 ].type && CORE::LOGLEVEL_BELOW_NORMAL == found[ 0 ].level );

                found = recorder.Find( "OgreNext: adaptertest normal message" );
                ASSERT_TRUE( 1 == found.size() );
                if ( 1 == found.size() )
                    ASSERT_TRUE( CORE::LOG_SYSTEM == found[ 0 ].type && CORE::LOGLEVEL_NORMAL == found[ 0 ].level );

                found = recorder.Find( "OgreNext: adaptertest critical message" );
                ASSERT_TRUE( 1 == found.size() );
                if ( 1 == found.size() )
                    ASSERT_TRUE( CORE::LOG_ERROR == found[ 0 ].type && CORE::LOGLEVEL_CRITICAL == found[ 0 ].level );
            }

            // the manager of the adapter goes with it and the log of OgreNext does not make files
            ASSERT_TRUE( GUCEF_NULL == Ogre::LogManager::getSingletonPtr() );
            ASSERT_FALSE( CORE::FileExists( "OgreGucef" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestAdapterOnExistingManager( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Log adapter: an OgreNext log manager that exists already is used and left to its owner" )
        try
        {
            Ogre::LogManager* ownerManager = new Ogre::LogManager();
            Ogre::Log* ownerLog = ownerManager->createLog( "owner", true, false, true );
            ASSERT_TRUE( GUCEF_NULL != ownerLog );

            {
                PLUGINGLUE::OGRENEXT::COgreNextLogAdapter adapter;
                ASSERT_TRUE( ownerManager == Ogre::LogManager::getSingletonPtr() );
                ASSERT_TRUE( adapter.GetLog() == ownerManager->getDefaultLog() );
            }

            // the manager of the owner is still there, with its own log
            ASSERT_TRUE( ownerManager == Ogre::LogManager::getSingletonPtr() );
            ASSERT_TRUE( ownerLog == ownerManager->getLog( "owner" ) );
            delete ownerManager;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformLogAdapterTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.LogAdapter" );

    TestLevelMapping();
    TestLineMacros();
    TestAdapterOnOgreLog();
    TestAdapterOnExistingManager();
}

/*-------------------------------------------------------------------------*/
