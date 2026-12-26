/*
 *  gucefDRNUTILS: GUCEF module providing remote view and control of job schedulers and the task manager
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

#ifndef GUCEF_DRNUTILS_CSESSIONAGREEMENTMEMBER_H
#define GUCEF_DRNUTILS_CSESSIONAGREEMENTMEMBER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_DRN_CDRNDATAGRID_H
#include "gucefDRN_CDRNDataGrid.h"
#define GUCEF_DRN_CDRNDATAGRID_H
#endif /* GUCEF_DRN_CDRNDATAGRID_H ? */

#ifndef GUCEF_DRNUTILS_MACROS_H
#include "gucefDRNUTILS_macros.h"
#define GUCEF_DRNUTILS_MACROS_H
#endif /* GUCEF_DRNUTILS_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRNUTILS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What a CSessionAgreement knows of the values of one member of its session */
class GUCEF_DRNUTILS_PUBLIC_CPP CSessionAgreementMember
{
    public:

    typedef CORE::CString::StringMap TValueMap;

    enum EMemberState
    {
        MEMBERSTATE_WAITING     = 0 ,   /**< its values or those of the sequencer are not (all) here */
        MEMBERSTATE_AGREES      = 1 ,
        MEMBERSTATE_DIFFERS     = 2 ,
        MEMBERSTATE_INVALID     = 3     /**< it publishes what is no set of values: too much, too long, or no text */
    };
    typedef enum EMemberState TMemberState;

    UInt32 peerId;
    const DRN::CDRNDataGrid* grid;      /**< the grid the values were read from, NULL for none */
    UInt32 updateTick;                  /**< and how far it was */
    bool isComplete;                    /**< the values are all of one publication */
    bool isValid;
    TValueMap values;
    CORE::CString digest;               /**< of the values */
    TMemberState state;

    CSessionAgreementMember( void );

    /** Forgets the values */
    void Clear( void );

    /** Reads the values of the grid when they changed since the last time. Under the lock of the node. */
    void ReadGrid( const DRN::CDRNDataGrid& source );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRNUTILS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRNUTILS_CSESSIONAGREEMENTMEMBER_H ? */
