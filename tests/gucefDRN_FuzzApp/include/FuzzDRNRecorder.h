/*
 *  gucefDRN_FuzzApp: GUCEF fuzz test application for the DRN module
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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNRECORDER_H
#define GUCEF_DRN_FUZZAPP_FUZZDRNRECORDER_H

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGERECORD_H
#include "FuzzDRNMessageRecord.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGERECORD_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGERECORD_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

/** Records what the links of a node receive */
class CFuzzDRNRecorder : public CORE::CObserver
{
    public:

    CFuzzDRNRecorder( TFuzzDRNMessageRecordVector& records, bool isHost );
    virtual ~CFuzzDRNRecorder();

    void Watch( DRN::CDRNNode& node );

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CFuzzDRNRecorder( const CFuzzDRNRecorder& src );
    CFuzzDRNRecorder& operator=( const CFuzzDRNRecorder& src );

    TFuzzDRNMessageRecordVector& m_records;
    bool m_isHost;
};

}; /* namespace DRNFUZZ */

#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNRECORDER_H ? */
