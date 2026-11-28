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

#ifndef GUCEF_GUPPACK_CGUPPACKCOMPACTIONPOLICY_H
#define GUCEF_GUPPACK_CGUPPACKCOMPACTIONPOLICY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_ETYPES_H
#include "gucefGUPPACK_ETypes.h"
#define GUCEF_GUPPACK_ETYPES_H
#endif /* GUCEF_GUPPACK_ETYPES_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKLAYERMETRICS_H
#include "gucefGUPPACK_CGupPackLayerMetrics.h"
#define GUCEF_GUPPACK_CGUPPACKLAYERMETRICS_H
#endif /* GUCEF_GUPPACK_CGUPPACKLAYERMETRICS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCOMPACTIONDECISION_H
#include "gucefGUPPACK_CGupPackCompactionDecision.h"
#define GUCEF_GUPPACK_CGUPPACKCOMPACTIONDECISION_H
#endif /* GUCEF_GUPPACK_CGUPPACKCOMPACTIONDECISION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  When a chain of layers is compacted: the thresholds, each of which is a reason to compact, and 0 switches a threshold off.
 *  The figures that they are checked against are those of CGupPackLayerMetrics. A class with private members; the defaults are
 *  those of the constructor. Evaluate() is a pure decision: it changes nothing and can be asked after every update and at start.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackCompactionPolicy
{
    public:

    CGupPackCompactionPolicy( void );

    ~CGupPackCompactionPolicy();

    /** compact when the chain has more layers than this */
    UInt32 GetMaxLayerCount( void ) const;
    void SetMaxLayerCount( UInt32 value );

    /** compact when the delta packs together are more than this share of the base pack, in percent */
    UInt32 GetMaxDeltaPercentOfBase( void ) const;
    void SetMaxDeltaPercentOfBase( UInt32 value );

    /** compact when the layers replace or delete more than this share of the size of the base, in percent: the space that the replaced content takes */
    UInt32 GetMaxReplacedPercentOfBase( void ) const;
    void SetMaxReplacedPercentOfBase( UInt32 value );

    /** compact when more than this share of the blocks of the changed files lie in delta packs and not in the base pack, in percent */
    UInt32 GetMaxOutsideBasePercent( void ) const;
    void SetMaxOutsideBasePercent( UInt32 value );

    /** compact when a read of a changed file touches more than this number of layers on average, in hundredths (250 = two and a half) */
    UInt32 GetMaxReadAmplificationHundredths( void ) const;
    void SetMaxReadAmplificationHundredths( UInt32 value );

    /** compact when mounting the chain took longer than this, measured by the caller and given to Evaluate() */
    UInt32 GetMaxMountMilliseconds( void ) const;
    void SetMaxMountMilliseconds( UInt32 value );

    /**
     *  Decides for a chain of layers: the decision is to compact when any threshold that is switched on is exceeded, and says which.
     *  A chain without layers is never compacted.
     *  @param measuredMountMilliseconds how long the last mount of the chain took, 0 when it is not known
     */
    void Evaluate( const CGupPackLayerMetrics& metrics, UInt32 measuredMountMilliseconds, CGupPackCompactionDecision& decision ) const;

    private:

    UInt32 m_maxLayerCount;
    UInt32 m_maxDeltaPercentOfBase;
    UInt32 m_maxReplacedPercentOfBase;
    UInt32 m_maxOutsideBasePercent;
    UInt32 m_maxReadAmplificationHundredths;
    UInt32 m_maxMountMilliseconds;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKCOMPACTIONPOLICY_H ? */
