/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PRODMAN_CFLEETTARGETSELECTOR_H
#define GUCEF_PRODMAN_CFLEETTARGETSELECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PRODMAN_CFLEETNODEINFO_H
#include "gucefPRODMAN_CFleetNodeInfo.h"
#define GUCEF_PRODMAN_CFLEETNODEINFO_H
#endif /* GUCEF_PRODMAN_CFLEETNODEINFO_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Which machines an order addresses. Every criterion that is not empty restricts the selection, and a node has to
 *  pass all of them:
 *
 *      machineIds              the machine id is one of the list
 *      namePatterns            the name matches one of the patterns ('*' any characters, '?' one character)
 *      osList, archList        the os, the arch is one of the list
 *      requiredCapabilities    the node lists every one of them
 *
 *  All comparisons ignore case. An entirely empty selector matches nothing: an order must name its targets.
 *  The selector does not look at the approval of a node; the coordinator only offers approved nodes.
 *  Name patterns are glob patterns of CORE::CGlobPattern; besides '*' and '?' they can hold [abc] classes and {a,b}
 *  alternatives.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CFleetTargetSelector : public CORE::CIDataNodeSerializable
{
    public:

    CORE::CString::StringVector machineIds;
    CORE::CString::StringVector namePatterns;
    CORE::CString::StringVector osList;
    CORE::CString::StringVector archList;
    CORE::CString::StringVector requiredCapabilities;

    CFleetTargetSelector( void );

    CFleetTargetSelector( const CFleetTargetSelector& src );

    virtual ~CFleetTargetSelector();

    CFleetTargetSelector& operator=( const CFleetTargetSelector& src );

    bool operator==( const CFleetTargetSelector& other ) const;

    bool operator!=( const CFleetTargetSelector& other ) const;

    /** No criterion at all: such a selector matches nothing */
    bool IsEmpty( void ) const;

    bool Matches( const CFleetNodeInfo& node ) const;

    /** Whether the name matches one of the patterns, ignoring case; false for an empty list */
    static bool MatchesAnyPattern( const CORE::CString& name, const CORE::CString::StringVector& patterns );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CFLEETTARGETSELECTOR_H ? */
