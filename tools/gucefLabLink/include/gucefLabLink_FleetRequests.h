/*
 *  gucefLabLink: links the machines of a home network to its k3s cluster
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

#ifndef GUCEF_LABLINK_FLEETREQUESTS_H
#define GUCEF_LABLINK_FLEETREQUESTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "gucefLabLink_Store.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFLabLink {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  How the commands of the fleet reach the running hub, as --approve reaches it through the approvals file: through
 *  files of the state directory, which only the administrators can write. A command drops a request document
 *  (JSON) in fleet/requests as <id>.request, the hub takes it within a moment (CFleetHub::Update()), carries it out
 *  and leaves the answer as <id>.response, which the command reads and removes. Both are written with the access of
 *  the other files of the state directory (an answer can hold the code of a pairing window, a secret) and appear
 *  whole: they are written beside their name and then renamed. The ids are 32 random hex digits.
 *
 *  A request: { "command": <name>, "argument": text, "seconds": n, "order": { the order document } }.
 *  An answer: { "ok": bool, "error": text, ... what the command gives }.
 */
class CFleetRequests
{
    public:

    static const char* RequestDir;              /**< "fleet/requests", below the state directory */

    /** A request the hub took */
    struct SRequest
    {
        GUCEF::CORE::CString id;
        GUCEF::CORE::CDataNode document;
        bool readable;                          /**< false: the file was not a JSON document; the answer says so */

        SRequest( void ) : id(), document(), readable( false ) {}
    };
    typedef GUCEF::vector< SRequest > TRequestVector;

    /** The command line: drops the request, its id in id */
    static bool Submit( const CStore& store, const GUCEF::CORE::CDataNode& request, GUCEF::CORE::CString& id, GUCEF::CORE::CString& problem );

    /** The command line: the answer when it is there (ready), which is then removed */
    static bool Collect( const CStore& store, const GUCEF::CORE::CString& id, GUCEF::CORE::CDataNode& answer, bool& ready, GUCEF::CORE::CString& problem );

    /** The command line gives up: the request and an answer are removed */
    static void Withdraw( const CStore& store, const GUCEF::CORE::CString& id );

    /** The hub: takes the requests that are there, at most maxCount, and removes their files */
    static void Take( const CStore& store, GUCEF::UInt32 maxCount, TRequestVector& requests );

    /** The hub: leaves the answer of a request */
    static bool Answer( const CStore& store, const GUCEF::CORE::CString& id, const GUCEF::CORE::CDataNode& answer, GUCEF::CORE::CString& problem );

    /** The hub: removes answers nobody collected within maxAgeInSecs (a command that gave up) */
    static void Sweep( const CStore& store, GUCEF::UInt32 maxAgeInSecs );

    /** A data document as JSON text and back, with the JSON codec (dstorepluginJSONPARSER) */
    static bool ToJson( const GUCEF::CORE::CDataNode& document, GUCEF::CORE::CString& json );
    static bool FromJson( const GUCEF::CORE::CString& json, GUCEF::CORE::CDataNode& document );

    /** Whether the text is an id of a request */
    static bool IsRequestId( const GUCEF::CORE::CString& id );

    private:

    CFleetRequests( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFLabLink */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LABLINK_FLEETREQUESTS_H ? */
