include("D:/Semester_1/PF Lab/PF Project/game/build/Desktop_Qt_6_12_1_MinGW_64_bit_Debug/.qt/QtDeploySupport.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/game-plugins.cmake" OPTIONAL)
set(__QT_DEPLOY_I18N_CATALOGS "qtbase")

qt6_deploy_runtime_dependencies(
    EXECUTABLE "D:/Semester_1/PF Lab/PF Project/game/build/Desktop_Qt_6_12_1_MinGW_64_bit_Debug/game.exe"
    GENERATE_QT_CONF
)
