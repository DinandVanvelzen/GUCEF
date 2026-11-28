/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefPATCHER_CReleasePackDelta.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CReleasePackDelta::ViewDirectory = ".release/deltas";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CReleasePackDelta::CReleasePackDelta( void )
    : CORE::CIDataNodeSerializable()
    , fromVersion()
    , toVersion()
    , file()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleasePackDelta::CReleasePackDelta( const CReleasePackDelta& src )
    : CORE::CIDataNodeSerializable( src )
    , fromVersion( src.fromVersion )
    , toVersion( src.toVersion )
    , file( src.file )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleasePackDelta::~CReleasePackDelta()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleasePackDelta&
CReleasePackDelta::operator=( const CReleasePackDelta& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        fromVersion = src.fromVersion;
        toVersion = src.toVersion;
        file = src.file;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePackDelta::operator==( const CReleasePackDelta& other ) const
{GUCEF_TRACE;

    return fromVersion == other.fromVersion && toVersion == other.toVersion && file == other.file;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CReleasePackDelta::MakeViewPath( const CORE::CString& blob )
{GUCEF_TRACE;

    return ViewDirectory + "/" + blob;
}

/*-------------------------------------------------------------------------*/

UInt64
CReleasePackDelta::GetFetchBytes( void ) const
{GUCEF_TRACE;

    return file.storedSize;
}

/*-------------------------------------------------------------------------*/

void
CReleasePackDelta::Validate( CReleaseValidationReport& report ) const
{GUCEF_TRACE;

    Validate( report, CReleaseDocumentRules::SLimits() );
}

/*-------------------------------------------------------------------------*/

void
CReleasePackDelta::Validate( CReleaseValidationReport& report, const CReleaseDocumentRules::SLimits& limits ) const
{GUCEF_TRACE;

    if ( !CORE::IsLowerHexDigest( fromVersion, CReleaseDocumentRules::DigestHexDigits ) )
        report.Add( CReleaseValidationReport::ISSUE_BAD_PACK_DELTA, file.path, "from is not a version digest" );
    if ( !CORE::IsLowerHexDigest( toVersion, CReleaseDocumentRules::DigestHexDigits ) )
        report.Add( CReleaseValidationReport::ISSUE_BAD_PACK_DELTA, file.path, "to is not a version digest" );
    if ( fromVersion == toVersion )
        report.Add( CReleaseValidationReport::ISSUE_BAD_PACK_DELTA, file.path, "a delta from a version to itself" );

    // the delta is a file of the release view: its path is the one the blob gives, so the view can serve it by the blob alone
    if ( file.path != MakeViewPath( file.blob ) )
        report.Add( CReleaseValidationReport::ISSUE_BAD_PACK_DELTA, file.path, "the path is not the view path of the blob" );
    if ( file.executable || !file.attributes.empty() )
        report.Add( CReleaseValidationReport::ISSUE_BAD_PACK_DELTA, file.path, "a delta file has no executable bit and no attributes" );
    file.Validate( report, limits );
}

/*-------------------------------------------------------------------------*/

bool
CReleasePackDelta::Serialize( CORE::CDataNode& domRootNode                        ,
                              const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "from", fromVersion );
    domRootNode.SetAttribute( "to", toVersion );
    return file.Serialize( domRootNode, settings );
}

/*-------------------------------------------------------------------------*/

bool
CReleasePackDelta::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CReleasePackDelta delta;
    delta.fromVersion = CReleaseDocumentRules::ReadString( domRootNode, "from" );
    delta.toVersion = CReleaseDocumentRules::ReadString( domRootNode, "to" );
    if ( !delta.file.Deserialize( domRootNode, settings ) )
        return false;
    *this = delta;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CReleasePackDelta::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CReleasePackDelta( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CReleasePackDelta::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PATCHER::CReleasePackDelta";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
