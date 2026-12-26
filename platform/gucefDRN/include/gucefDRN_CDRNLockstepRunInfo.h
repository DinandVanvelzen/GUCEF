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

#ifndef GUCEF_DRN_CDRNLOCKSTEPRUNINFO_H
#define GUCEF_DRN_CDRNLOCKSTEPRUNINFO_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNLOCKSTEPMEMBERINFO_H
#include "gucefDRN_CDRNLockstepMemberInfo.h"
#define GUCEF_DRN_CDRNLOCKSTEPMEMBERINFO_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPMEMBERINFO_H ? */

#ifndef GUCEF_DRN_CDRNLOCKSTEPSETTINGS_H
#include "gucefDRN_CDRNLockstepSettings.h"
#define GUCEF_DRN_CDRNLOCKSTEPSETTINGS_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPSETTINGS_H ? */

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

/** What every member of a run starts from: the settings, the roster and data of the application */
class GUCEF_DRN_EXPORT_CPP CDRNLockstepRunInfo
{
    public:

    typedef GUCEF::vector< CDRNLockstepMemberInfo > TMemberInfoVector;

    CDRNLockstepRunInfo( void );

    /** NULL when there is no such member */
    CDRNLockstepMemberInfo* FindMember( UInt32 memberId );
    const CDRNLockstepMemberInfo* FindMember( UInt32 memberId ) const;

    /** The member with the peer id, NULL when there is none */
    const CDRNLockstepMemberInfo* FindMemberByPeer( UInt32 peerId ) const;

    void Write( CDRNWireWriter& writer ) const;

    bool Read( CDRNWireReader& reader );

    /** The settings of the run; their input delay is the one that it starts with */
    const CDRNLockstepSettings& GetSettings( void ) const { return m_settings; }
    CDRNLockstepSettings& GetSettings( void ) { return m_settings; }
    void SetSettings( const CDRNLockstepSettings& value ) { m_settings = value; }

    /** By member id, the host first */
    const TMemberInfoVector& GetMembers( void ) const { return m_members; }
    TMemberInfoVector& GetMembers( void ) { return m_members; }

    /** What the application of the host gave to CDRNLockstep::Start(), for example a random seed */
    const CORE::CDynamicBuffer& GetRunData( void ) const { return m_runData; }
    CORE::CDynamicBuffer& GetRunData( void ) { return m_runData; }
    void SetRunData( const CORE::CDynamicBuffer& value ) { m_runData = value; }

    private:

    CDRNLockstepSettings m_settings;
    TMemberInfoVector m_members;
    CORE::CDynamicBuffer m_runData;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLOCKSTEPRUNINFO_H ? */
