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

#ifndef GUCEF_DRN_CDRNLEADERRANKINGSETTINGS_H
#define GUCEF_DRN_CDRNLEADERRANKINGSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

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
 *  The numbers of the formula that ranks who becomes leader, a part of CDRNLeaderElectionSettings, section "Ranking".
 *  They are the leader's and travel in the roster, so that every member computes the same
 */
class GUCEF_DRN_EXPORT_CPP CDRNLeaderRankingSettings : public CORE::CIConfigurable
{
    public:

    static const CORE::CString ClassTypeName;

    UInt32 m_qualityWeight;                   /**< of a link; with the three below together 100 */
    UInt32 m_typeWeight;
    UInt32 m_directWeight;
    UInt32 m_incomingWeight;
    UInt32 m_worstLinkWeight;                 /**< what the worst link of a node counts, against all its links together */
    UInt32 m_averageLinkWeight;
    UInt32 m_networkStep;                     /**< within a step of this size the machine decides */
    UInt32 m_relayOnlyDeduction;              /**< taken off the network of a relay-only member, at most 1000 */
    UInt32 m_ramWeight;                       /**< of the machine; with the three below together 100 */
    UInt32 m_coresWeight;
    UInt32 m_slowClockWeight;
    UInt32 m_fastClockWeight;
    UInt32 m_ramLimitMiB;                     /**< more than this counts as this */
    UInt32 m_coresLimit;
    UInt32 m_slowClockLimitMHz;
    UInt32 m_fastClockLimitMHz;
    GUCEF::map< CORE::CString, UInt32 > m_channelTypePoints;  /**< points per channel type, 0 to 1000; "*" is every other one */
    GUCEF::map< CORE::CString, UInt32 > m_figureWeights;  /**< of the figures of the application (CIDRNLeaderFigureSource), together at most 100 */

    CDRNLeaderRankingSettings( void );
    CDRNLeaderRankingSettings( const CDRNLeaderRankingSettings& src );
    virtual ~CDRNLeaderRankingSettings();
    CDRNLeaderRankingSettings& operator=( const CDRNLeaderRankingSettings& src );

    /** Whether the values go together; whyNot receives what does not */
    bool IsValid( CORE::CString* whyNot = GUCEF_NULL ) const;

    /** The points of a channel type, those of "*" for one that is not named */
    UInt32 GetChannelTypePoints( const CORE::CString& channelType ) const;

    void Write( CDRNWireWriter& writer ) const;

    /** False when the data is cut off or not valid */
    bool Read( CDRNWireReader& reader );

    virtual bool SaveConfig( CORE::CDataNode& cfg ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadConfig( const CORE::CDataNode& cfg ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLEADERRANKINGSETTINGS_H ? */
