/*
 *  gucefANDROIDGLUE: GUCEF module that runs GUCEF applications in an Android activity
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

#ifndef GUCEF_ANDROIDGLUE_CANDROIDPULSEOBSERVER_H
#define GUCEF_ANDROIDGLUE_CANDROIDPULSEOBSERVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_ANDROIDGLUE_MACROS_H
#include "gucefANDROIDGLUE_macros.h"
#define GUCEF_ANDROIDGLUE_MACROS_H
#endif /* GUCEF_ANDROIDGLUE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANDROIDGLUE {

class CAndroidAppContext;

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Calls ProcessInput() of the context on every pulse, so the input is handled also when the looper sources are quiet */
class GUCEF_ANDROIDGLUE_PUBLIC_CPP CAndroidPulseObserver : public CORE::CObserver
{
    public:

    explicit CAndroidPulseObserver( CAndroidAppContext* context );

    virtual ~CAndroidPulseObserver();

    void Start( void );

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventId               ,
                           CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CAndroidPulseObserver( const CAndroidPulseObserver& src );
    CAndroidPulseObserver& operator=( const CAndroidPulseObserver& src );

    CAndroidAppContext* m_context;
    bool m_started;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ANDROIDGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANDROIDGLUE_CANDROIDPULSEOBSERVER_H ? */
