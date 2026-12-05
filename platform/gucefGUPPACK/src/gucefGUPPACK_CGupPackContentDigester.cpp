/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#include <string.h>

#include "gucefGUPPACK_CGupPackContentDigester.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** the work of one file */
class CDigestItem : public IGupPackWorkItem
{
    public:

    CDigestItem( void ) : m_root( GUCEF_NULL ), m_ok( false ) { memset( m_digest, 0, sizeof( m_digest ) ); }

    void Set( IGupPackRootSource* root, const CORE::CString& path ) { m_root = root; m_path = path; m_ok = false; }
    bool IsOk( void ) const { return m_ok; }
    const CORE::CString& GetPath( void ) const { return m_path; }
    const UInt8* GetDigest( void ) const { return m_digest; }

    virtual void Execute( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_ok = m_root->GetContentDigest( m_path, m_digest );
    }

    private:

    IGupPackRootSource* m_root;
    CORE::CString m_path;
    UInt8 m_digest[ 32 ];
    bool m_ok;
};

}


/*-------------------------------------------------------------------------*/


CGupPackContentDigester::CGupPackContentDigester( IGupPackRootSource& root, bool useWorkers )
    : m_root( root )
    , m_useWorkers( useWorkers )
    , m_digests()
    , m_error()
{GUCEF_TRACE;

}


/*-------------------------------------------------------------------------*/


CGupPackContentDigester::~CGupPackContentDigester()
{GUCEF_TRACE;

}


/*-------------------------------------------------------------------------*/


bool
CGupPackContentDigester::Compute( const GUCEF::vector< CORE::CString >& paths )
{GUCEF_TRACE;

    GUCEF::vector< CORE::CString > todo;
    for ( size_t i = 0; i < paths.size(); ++i )
        if ( m_digests.find( paths[ i ] ) == m_digests.end() )
            todo.push_back( paths[ i ] );
    if ( todo.empty() )
        return true;

    const bool parallel = m_useWorkers && m_root.AllowsParallelReads();
    GUCEF::vector< CDigestItem > items( todo.size() );
    {
        CGupPackWorkGroup group;
        for ( size_t i = 0; i < todo.size(); ++i )
        {
            items[ i ].Set( &m_root, todo[ i ] );
            if ( parallel )
                group.Run( &items[ i ] );
            else
                items[ i ].Execute();
        }
        group.Wait();
    }

    bool ok = true;
    for ( size_t i = 0; i < items.size(); ++i )
    {
        if ( !items[ i ].IsOk() )
        {
            m_error = "The content of a file cannot be read: " + items[ i ].GetPath() + ": " + m_root.GetErrorMessage();
            ok = false;
            continue;
        }
        SDigest digest;
        memcpy( digest.value, items[ i ].GetDigest(), 32 );
        m_digests[ items[ i ].GetPath() ] = digest;
    }
    return ok;
}


/*-------------------------------------------------------------------------*/


bool
CGupPackContentDigester::Get( const CORE::CString& path, UInt8* digest32 ) const
{GUCEF_TRACE;

    TDigestMap::const_iterator i = m_digests.find( path );
    if ( i == m_digests.end() )
        return false;
    memcpy( digest32, (*i).second.value, 32 );
    return true;
}


/*-------------------------------------------------------------------------*/

void
CGupPackContentDigester::Set( const CORE::CString& path, const UInt8* digest32 )
{GUCEF_TRACE;

    SDigest digest;
    memcpy( digest.value, digest32, 32 );
    m_digests[ path ] = digest;
}

/*-------------------------------------------------------------------------*/

void
CGupPackContentDigester::Remove( const CORE::CString& path )
{GUCEF_TRACE;

    m_digests.erase( path );
}

/*-------------------------------------------------------------------------*/



const CORE::CString&
CGupPackContentDigester::GetErrorMessage( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
