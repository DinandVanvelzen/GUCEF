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

#ifndef GUCEF_PRODMAN_CUPDATEOUTCOMEREPORT_H
#define GUCEF_PRODMAN_CUPDATEOUTCOMEREPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PRODUCTMAN_MACROS_H
#include "gucefPRODMAN_macros.h"
#define GUCEF_PRODUCTMAN_MACROS_H
#endif /* GUCEF_PRODUCTMAN_MACROS_H ? */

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
 *  What an update job reports to a telemetry sink (CIUpdateTelemetrySink): which product and channel, the kind of job, whether it worked, how it ended and the sequences before and after. Nothing that
 *  identifies the player or the machine is in it, and the error is the reason text of the engine.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CUpdateOutcomeReport : public CORE::CIDataNodeSerializable
{
    public:

    CUpdateOutcomeReport( void );

    CUpdateOutcomeReport( const CUpdateOutcomeReport& src );

    virtual ~CUpdateOutcomeReport();

    CUpdateOutcomeReport& operator=( const CUpdateOutcomeReport& src );

    bool operator==( const CUpdateOutcomeReport& other ) const;

    bool operator!=( const CUpdateOutcomeReport& other ) const;

    /** The product of the job */
    void SetProductId( const CORE::CString& value );

    const CORE::CString& GetProductId( void ) const;

    /** The channel of the install */
    void SetChannel( const CORE::CString& value );

    const CORE::CString& GetChannel( void ) const;

    /** "check", "prepare", "apply", "recover", "verify" or "repair" */
    void SetJobKind( const CORE::CString& value );

    const CORE::CString& GetJobKind( void ) const;

    /** The job worked */
    void SetSuccess( bool value );

    bool GetSuccess( void ) const;

    /** The job was cancelled */
    void SetCancelled( bool value );

    bool GetCancelled( void ) const;

    /** How the job ended, as CUpdateTarget gives it */
    void SetOutcome( const CORE::CString& value );

    const CORE::CString& GetOutcome( void ) const;

    /** The reason of a failure, empty after a success */
    void SetError( const CORE::CString& value );

    const CORE::CString& GetError( void ) const;

    /** The sequence installed after the job */
    void SetFromSequence( UInt64 value );

    UInt64 GetFromSequence( void ) const;

    /** The sequence the job worked on, 0 for none */
    void SetToSequence( UInt64 value );

    UInt64 GetToSequence( void ) const;

    /** Adds what is wrong to the problems, each prefixed with 'where' */
    void Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::CString m_productId;
    CORE::CString m_channel;
    CORE::CString m_jobKind;
    bool m_success;
    bool m_cancelled;
    CORE::CString m_outcome;
    CORE::CString m_error;
    UInt64 m_fromSequence;
    UInt64 m_toSequence;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CUPDATEOUTCOMEREPORT_H ? */
