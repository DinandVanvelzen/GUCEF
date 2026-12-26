/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_DRN_CDRNMEMBERVOTECHOICE_H
#define GUCEF_DRN_CDRNMEMBERVOTECHOICE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#include "gucefDRN_CDRNLeadershipProtocol.h"
#define GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#endif /* GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A choice of a member vote, named by the application
 */
class GUCEF_DRN_EXPORT_CPP CDRNMemberVoteChoice
{
    public:

    enum TEffect
    {
        EFFECT_NONE = 0         ,   /**< nothing: the application gets the result as an event */
        EFFECT_DROP_MISSING     ,   /**< the session goes on without the missing members */
        EFFECT_END_SESSION          /**< the session ends, the name of the choice being the reason */
    };

    CORE::CString m_name;                     /**< text of the application, not interpreted */
    TEffect m_effect;                         /**< what happens when the choice gets the majority */

    CDRNMemberVoteChoice( void );

    void Write( CDRNWireWriter& writer ) const;

    /** False when the data is cut off or cannot be */
    bool Read( CDRNWireReader& reader );

    CDRNMemberVoteChoice( const CORE::CString& choiceName, TEffect choiceEffect );

    static const char* EffectToString( TEffect effect );
    static TEffect StringToEffect( const CORE::CString& text, TEffect defaultEffect );
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CDRNMemberVoteChoice > TDRNMemberVoteChoiceVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNMEMBERVOTECHOICE_H ? */
