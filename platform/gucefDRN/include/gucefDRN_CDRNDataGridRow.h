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

#ifndef GUCEF_DRN_CDRNDATAGRIDROW_H
#define GUCEF_DRN_CDRNDATAGRIDROW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CVARIANT_H
#include "gucefCORE_CVariant.h"
#define GUCEF_CORE_CVARIANT_H
#endif /* GUCEF_CORE_CVARIANT_H ? */

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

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

/** A key of a CDRNDataGrid with its value and bookkeeping, copied from the grid (CDRNDataGrid::GetRows()) */
class GUCEF_DRN_EXPORT_CPP CDRNDataGridRow
{
    public:

    CDRNDataGridRow( void );

    const CORE::CVariant& GetKey( void ) const { return m_key; }
    void SetKey( const CORE::CVariant& value ) { m_key = value; }

    /** What was last read of it when the key has no value */
    const CORE::CVariant& GetValue( void ) const { return m_value; }
    void SetValue( const CORE::CVariant& value ) { m_value = value; }

    /** False for a removed key */
    bool HasValue( void ) const { return m_hasValue; }
    void SetHasValue( bool value ) { m_hasValue = value; }

    UInt32 GetRevision( void ) const { return m_revision; }
    void SetRevision( UInt32 value ) { m_revision = value; }

    /** The peer that wrote it last */
    UInt32 GetLastWriter( void ) const { return m_lastWriter; }
    void SetLastWriter( UInt32 value ) { m_lastWriter = value; }

    /** Session time in microseconds at which the last change was sent */
    UInt64 GetLastChangeSendTime( void ) const { return m_lastChangeSendTime; }
    void SetLastChangeSendTime( UInt64 value ) { m_lastChangeSendTime = value; }

    private:

    CORE::CVariant m_key;
    CORE::CVariant m_value;
    bool m_hasValue;
    UInt32 m_revision;
    UInt32 m_lastWriter;
    UInt64 m_lastChangeSendTime;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNDATAGRIDROW_H ? */
