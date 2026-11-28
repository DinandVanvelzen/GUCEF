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

#ifndef GUCEF_GUPPACK_CGUPPACKCOMPACTIONDECISION_H
#define GUCEF_GUPPACK_CGUPPACKCOMPACTIONDECISION_H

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
 *  What the compaction policy decided for a chain of layers, and why.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackCompactionDecision
{
    public:

    CGupPackCompactionDecision( void );

    ~CGupPackCompactionDecision();

    /** the chain is to be compacted */
    bool GetShouldCompact( void ) const;
    void SetShouldCompact( bool value );

    /** how many of the thresholds that are switched on are exceeded */
    UInt32 GetThresholdsExceeded( void ) const;
    void SetThresholdsExceeded( UInt32 value );

    /** the thresholds that are exceeded, in words; or why not */
    const CORE::CString& GetReason( void ) const;
    void SetReason( const CORE::CString& value );

    /** the figures that the decision was made on */
    const CGupPackLayerMetrics& GetMetrics( void ) const;
    void SetMetrics( const CGupPackLayerMetrics& value );

    private:

    bool m_shouldCompact;
    UInt32 m_thresholdsExceeded;
    CORE::CString m_reason;
    CGupPackLayerMetrics m_metrics;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKCOMPACTIONDECISION_H ? */
