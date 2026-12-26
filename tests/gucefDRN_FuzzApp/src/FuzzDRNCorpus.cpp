/*
 *  gucefDRN_FuzzApp: GUCEF fuzz test application for the DRN module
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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNCORPUS_H
#include "FuzzDRNCorpus.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNCORPUS_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNCORPUS_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

CFuzzDRNCorpus::CFuzzDRNCorpus( void )
    : CFuzzDRNSeedWriter()
    , m_names()
    , m_inputs()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CFuzzDRNCorpus::Add( const CORE::CString& name, const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    buffer.CopyFrom( size, data );
    m_names.push_back( name );
    m_inputs.push_back( buffer );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFuzzDRNCorpus::AddPath( const CORE::CString& path )
{GUCEF_TRACE;

    if ( CORE::DirExists( path ) )
    {
        // the order a folder is listed in differs between file systems
        GUCEF::set< CORE::CString > names;
        CORE::CFileSystemIterator iterator;
        if ( iterator.FindFirst( path ) )
        {
            do
            {
                CORE::CString name = iterator.GetResourceName();
                if ( name != "." && name != ".." )
                    names.insert( name );
            }
            while ( iterator.FindNext() );
        }
        for ( GUCEF::set< CORE::CString >::const_iterator i = names.begin(); i != names.end(); ++i )
        {
            if ( !AddPath( CORE::CombinePath( path, *i ) ) )
                return false;
        }
        return true;
    }

    CORE::CDynamicBuffer buffer;
    if ( !CORE::FileExists( path ) || !buffer.LoadContentFromFile( path ) )
        return false;
    m_names.push_back( path );
    m_inputs.push_back( buffer );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CFuzzDRNCorpus::GetCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_inputs.size();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CFuzzDRNCorpus::GetName( UInt32 index ) const
{GUCEF_TRACE;

    return m_names[ index ];
}

/*-------------------------------------------------------------------------*/

const CORE::CDynamicBuffer&
CFuzzDRNCorpus::GetInput( UInt32 index ) const
{GUCEF_TRACE;

    return m_inputs[ index ];
}

}; /* namespace DRNFUZZ */
