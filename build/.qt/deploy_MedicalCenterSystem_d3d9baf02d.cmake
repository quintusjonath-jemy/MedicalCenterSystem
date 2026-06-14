include("/home/jonath/Documents/code/C++/MedicalCenterSystem/build/.qt/QtDeploySupport.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/MedicalCenterSystem-plugins.cmake" OPTIONAL)
set(__QT_DEPLOY_I18N_CATALOGS "qtbase")

qt6_deploy_runtime_dependencies(
    EXECUTABLE "/home/jonath/Documents/code/C++/MedicalCenterSystem/build/MedicalCenterSystem"
    GENERATE_QT_CONF
)
