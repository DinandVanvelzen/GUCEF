/*
 *  gucefMcpCi: MCP server that hands the build matrix of a repository to the lab CI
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

#ifndef GUCEF_MCPCI_CCIARTIFACT_H
#define GUCEF_MCPCI_CCIARTIFACT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFMcpCi {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One file a run built that can be downloaded, such as a Debian package. Where the CI keeps it is the business of
 *  the backend: it is asked for by run and name.
 */
class CCiArtifact
{
    public:

    /** The largest file that is passed on */
    static const GUCEF::UInt64 MaxFileBytes = (GUCEF::UInt64) 512 * 1024 * 1024;

    GUCEF::CORE::CString name;
    GUCEF::CORE::CString kind;                      /**< "deb" */
    GUCEF::CORE::CString version;
    GUCEF::CORE::CString arch;
    GUCEF::CORE::CString fileName;                  /**< <name>_<version>_<arch>.deb */
    GUCEF::UInt64 sizeInBytes;                      /**< 0 when there is no file to download */
    GUCEF::CORE::CString sha256;                    /**< 64 lower case hexadecimal digits, empty when there is no file */
    GUCEF::CORE::CString status;                    /**< published, unchanged, blocked, failed or missing */
    GUCEF::CORE::CString::StringVector blockedBy;   /**< the failed tests that concern it */
    bool isProgram;                                 /**< it is what a build target is for, not only a part of one */
    GUCEF::CORE::CString::StringVector needs;       /**< for a program: the artifacts it needs to be installed, itself not included */

    CCiArtifact( void );

    /** Whether there is a file to download */
    bool IsAvailable( void ) const;

    bool LoadFromJson( const GUCEF::CORE::CDataNode& node );

    void SaveToJson( GUCEF::CORE::CDataNode& node ) const;

    /** Whether the text can be the name of an artifact: lower case letters, digits and . + ~ - , starting with a letter or digit */
    static bool IsValidName( const GUCEF::CORE::CString& text );

    /** Whether the text can be a version or architecture: letters, digits and . + ~ - */
    static bool IsValidVersion( const GUCEF::CORE::CString& text );

    /** The file name of a package; empty when one of the parts is not valid, so it is always a plain file name */
    static GUCEF::CORE::CString MakeDebFileName( const GUCEF::CORE::CString& name    ,
                                                 const GUCEF::CORE::CString& version ,
                                                 const GUCEF::CORE::CString& arch    );
};

/*-------------------------------------------------------------------------*/

/**
 *  The artifacts of a run
 */
class CCiArtifactList
{
    public:

    typedef GUCEF::vector< CCiArtifact > TArtifactVector;

    GUCEF::CORE::CString runId;             /**< the run id of the service ("<CI id>:<run>") */
    GUCEF::CORE::CString commit;
    GUCEF::CORE::CString ref;
    bool scratch;                           /**< built from uncommitted work: kept apart and for a short time */
    GUCEF::CORE::CString platform;          /**< what the packages are for, such as "bookworm/amd64" */
    TArtifactVector artifacts;

    CCiArtifactList( void );

    /** @return false with the reason when the node is not an artifact list */
    bool LoadFromJson( const GUCEF::CORE::CDataNode& node, GUCEF::CORE::CString& problem );

    void SaveToJson( GUCEF::CORE::CDataNode& node ) const;

    const CCiArtifact* Find( const GUCEF::CORE::CString& name ) const;
};

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFMcpCi */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MCPCI_CCIARTIFACT_H ? */
