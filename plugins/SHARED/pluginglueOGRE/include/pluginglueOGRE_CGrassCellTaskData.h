/*
 *  pluginglueOGRE: A grass cell job as the data of a task of the task manager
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


#ifndef GUCEF_PLUGINGLUE_OGRE_CGRASSCELLTASKDATA_H
#define GUCEF_PLUGINGLUE_OGRE_CGRASSCELLTASKDATA_H

#ifndef GUCEF_MT_CICLONEABLE_H
#include "gucefMT_CICloneable.h"
#define GUCEF_MT_CICLONEABLE_H
#endif /* GUCEF_MT_CICLONEABLE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

class CGrassCellJob;

/**
 *  The data of a task of CGrassCellTaskConsumer: the job to run. The job belongs to its creator (CGrassField), which keeps it
 *  and everything it reads alive until the future of the task is ready.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CGrassCellTaskData : public MT::CICloneable
{
    public:

    explicit CGrassCellTaskData( CGrassCellJob* job );
    CGrassCellTaskData( const CGrassCellTaskData& src );
    virtual ~CGrassCellTaskData() GUCEF_VIRTUAL_OVERRIDE;
    CGrassCellTaskData& operator=( const CGrassCellTaskData& src );

    virtual MT::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const char* GetCloneableTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    static const char* CloneableTypeName( void );

    CGrassCellJob* GetJob( void ) const;

    private:

    CGrassCellJob* m_job;
};

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

#endif /* GUCEF_PLUGINGLUE_OGRE_CGRASSCELLTASKDATA_H ? */
