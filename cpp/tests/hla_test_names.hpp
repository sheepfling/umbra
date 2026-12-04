#pragma once

// Names owned by the conformance FOM fixtures.  Standard MOM names live in
// internal/fom/hla_names.hpp; keeping these test-only values separate prevents
// a fixture typo from becoming part of the runtime catalog vocabulary.

namespace umbra::test::hla::wide {

namespace fom {

inline constexpr wchar_t customer[] = L"HLAobjectRoot.Customer";
inline constexpr wchar_t employee[] = L"HLAobjectRoot.Employee";
inline constexpr wchar_t employee_server[] = L"HLAobjectRoot.Employee.Server";
inline constexpr wchar_t tck_object[] = L"HLAobjectRoot.TckObject";
inline constexpr wchar_t tck_object_wrong_case[] = L"HLAobjectRoot.tckObject";
inline constexpr wchar_t tck_handle_object[] = L"HLAobjectRoot.TckHandleObject";
inline constexpr wchar_t tck_handle_object_child[] =
    L"HLAobjectRoot.TckHandleObject.TckHandleObjectChild";
inline constexpr wchar_t food_drink[] = L"HLAobjectRoot.Food.Drink";
inline constexpr wchar_t food_drink_soda[] = L"HLAobjectRoot.Food.Drink.Soda";
inline constexpr wchar_t food_drink_soda_light[] =
    L"HLAobjectRoot.Food.Drink.Soda.Light";
inline constexpr wchar_t regional_thing[] = L"HLAobjectRoot.RegionalThing";
inline constexpr wchar_t regional_ownership_fanout[] =
    L"HLAobjectRoot.UmbraRegionalOwnershipFanout";
inline constexpr wchar_t tck_attribute_merge_object[] =
    L"HLAobjectRoot.TckAttributeMergeObject";
inline constexpr wchar_t two_dimensional_regional_object[] =
    L"HLAobjectRoot.UmbraTwoDimensionalRegionObject";
inline constexpr wchar_t two_dimensional_regional_peer_object[] =
    L"HLAobjectRoot.UmbraTwoDimensionalRegionObjectPeer";
inline constexpr wchar_t three_dimensional_regional_object[] =
    L"HLAobjectRoot.UmbraThreeDimensionalRegionObject";
inline constexpr wchar_t available_attribute_base[] =
    L"HLAobjectRoot.UmbraAvailableAttributeBase";
inline constexpr wchar_t available_attribute_derived[] =
    L"HLAobjectRoot.UmbraAvailableAttributeBase.UmbraAvailableAttributeDerived";
inline constexpr wchar_t available_attribute_dimension[] =
    L"UmbraAvailableAttributeDimension";
inline constexpr wchar_t missing_exception_probe[] =
    L"HLAobjectRoot.UmbraMissingExceptionProbe";
inline constexpr wchar_t best_effort_transportation_object[] =
    L"HLAobjectRoot.UmbraBestEffortTransportationFixture";
inline constexpr wchar_t best_effort_transportation_attribute[] =
    L"UmbraBestEffortTransportationFixtureAttribute";
inline constexpr wchar_t tck_handle_interaction[] =
    L"HLAinteractionRoot.TckHandleInteraction";
inline constexpr wchar_t tck_handle_interaction_child[] =
    L"HLAinteractionRoot.TckHandleInteraction.TckHandleInteractionChild";
inline constexpr wchar_t tck_interaction_wrong_case[] =
    L"HLAinteractionRoot.tckInteraction";
inline constexpr wchar_t category_c_interaction[] =
    L"HLAinteractionRoot.HLAmanager.HLAfederate.TckCategoryCInteraction";

inline constexpr wchar_t attribute_fixture_base[] =
    L"HLAobjectRoot.UmbraAttributeFixtureBase";
inline constexpr wchar_t attribute_fixture_child[] =
    L"HLAobjectRoot.UmbraAttributeFixtureBase.UmbraAttributeFixtureChild";
inline constexpr wchar_t attribute_fixture_class[] =
    L"HLAobjectRoot.UmbraAttributeFixtureBase.UmbraAttributeFixtureClass";
inline constexpr wchar_t dimension_fixture_object[] =
    L"HLAobjectRoot.UmbraDimensionFixtureObject";
inline constexpr wchar_t directed_fixture_object[] =
    L"HLAobjectRoot.UmbraDirectedFixtureObject";
inline constexpr wchar_t directed_receipt_target_base[] =
    L"HLAobjectRoot.UmbraDirectedReceiptTargetBase";
inline constexpr wchar_t directed_receipt_target_child[] =
    L"HLAobjectRoot.UmbraDirectedReceiptTargetBase.UmbraDirectedReceiptTargetChild";
inline constexpr wchar_t parameter_fixture_base[] =
    L"HLAinteractionRoot.UmbraParameterFixtureBase";
inline constexpr wchar_t tck_parameter_merge_interaction[] =
    L"HLAinteractionRoot.TckParameterMergeInteraction";
inline constexpr wchar_t tck_nrg_interaction[] =
    L"HLAinteractionRoot.TckInteraction";
inline constexpr wchar_t fdd_preferred_receive_interaction[] =
    L"HLAinteractionRoot.UmbraFddPreferredReceiveInteraction";
inline constexpr wchar_t fdd_preferred_timestamped_interaction[] =
    L"HLAinteractionRoot.UmbraFddPreferredTimestampedInteraction";
inline constexpr wchar_t parameter_fixture_child[] =
    L"HLAinteractionRoot.UmbraParameterFixtureBase.UmbraParameterFixtureChild";
inline constexpr wchar_t reference_fixture_class[] =
    L"HLAobjectRoot.UmbraReferenceFixtureClass";
inline constexpr wchar_t transportation_fixture_object[] =
    L"HLAobjectRoot.UmbraTransportationFixtureObject";
inline constexpr wchar_t transportation_regional_object[] =
    L"HLAobjectRoot.UmbraTransportationRegionalObject";
inline constexpr wchar_t tck_transport_regional_object[] =
    L"HLAobjectRoot.TckTransportRegionalObject";

inline constexpr wchar_t customer_seated[] =
    L"HLAinteractionRoot.CustomerTransactions.CustomerSeated";
inline constexpr wchar_t food_served[] =
    L"HLAinteractionRoot.CustomerTransactions.FoodServed";
inline constexpr wchar_t main_course_served[] =
    L"HLAinteractionRoot.CustomerTransactions.FoodServed.MainCourseServed";
inline constexpr wchar_t two_dimensional_regional_interaction[] =
    L"HLAinteractionRoot.UmbraTwoDimensionalRegionInteraction";
inline constexpr wchar_t server_take_order[] =
    L"HLAinteractionRoot.ServerAction.TakeOrder";
inline constexpr wchar_t dimension_fixture_interaction[] =
    L"HLAinteractionRoot.UmbraDimensionFixtureInteraction";
inline constexpr wchar_t directed_fixture_interaction[] =
    L"HLAinteractionRoot.UmbraDirectedFixtureInteraction";
inline constexpr wchar_t directed_receipt_base[] =
    L"HLAinteractionRoot.UmbraDirectedReceiptBase";
inline constexpr wchar_t directed_receipt_child[] =
    L"HLAinteractionRoot.UmbraDirectedReceiptBase.UmbraDirectedReceiptChild";
inline constexpr wchar_t interaction_base[] =
    L"HLAinteractionRoot.UmbraInteractionBase";
inline constexpr wchar_t interaction_middle[] =
    L"HLAinteractionRoot.UmbraInteractionBase.UmbraInteractionMiddle";
inline constexpr wchar_t interaction_child[] =
    L"HLAinteractionRoot.UmbraInteractionBase.UmbraInteractionMiddle."
    L"UmbraInteractionChild";
inline constexpr wchar_t parameter_fixture_child_interaction[] =
    L"HLAinteractionRoot.UmbraParameterFixtureBase.UmbraParameterFixtureChild";
inline constexpr wchar_t transportation_fixture_interaction[] =
    L"HLAinteractionRoot.UmbraTransportationFixtureInteraction";
inline constexpr wchar_t transportation_regional_interaction[] =
    L"HLAinteractionRoot.UmbraTransportationRegionalInteraction";
inline constexpr wchar_t extended_set_switches[] =
    L"HLAinteractionRoot.HLAmanager.HLAfederate.HLAadjust.HLAsetSwitches."
    L"UmbraExtendedSetSwitches";

inline constexpr wchar_t missing_object[] = L"HLAobjectRoot.Missing";
inline constexpr wchar_t missing_object_for_interaction[] =
    L"HLAobjectRoot.MissingForInteractionFailure";
inline constexpr wchar_t missing_interaction[] =
    L"HLAinteractionRoot.MissingInteraction";
inline constexpr wchar_t missing_interaction_base[] =
    L"HLAinteractionRoot.Missing";

}  // namespace fom

namespace standard {

inline constexpr wchar_t automatic_resign_action[] = L"HLAautomaticResignAction";
inline constexpr wchar_t best_effort_transportation[] = L"HLAbestEffort";
inline constexpr wchar_t object_root[] = L"HLAobjectRoot";
inline constexpr wchar_t interaction_root[] = L"HLAinteractionRoot";
inline constexpr wchar_t federate[] = L"HLAfederate";
inline constexpr wchar_t object_class[] = L"HLAobjectClass";
inline constexpr wchar_t service[] = L"HLAservice";
inline constexpr wchar_t exception[] = L"HLAexception";
inline constexpr wchar_t service_reporting[] = L"HLAserviceReporting";
inline constexpr wchar_t federate_name[] = L"HLAfederateName";
inline constexpr wchar_t privilege_to_delete_object[] =
    L"HLAprivilegeToDeleteObject";
inline constexpr wchar_t reliable_transportation[] = L"HLAreliable";
inline constexpr wchar_t report_service_file[] = L"HLAreportServiceFile";
inline constexpr wchar_t report_exception_interaction[] =
    L"HLAinteractionRoot.HLAmanager.HLAfederate.HLAreport.HLAreportException";
inline constexpr wchar_t report_mim_data_interaction[] =
    L"HLAinteractionRoot.HLAmanager.HLAfederation.HLAreport.HLAreportMIMdata";
inline constexpr wchar_t report_synchronization_points_interaction[] =
    L"HLAinteractionRoot.HLAmanager.HLAfederation.HLAreport.HLAreportSynchronizationPoints";
inline constexpr wchar_t unsubscribe_object_class_attributes_interaction[] =
    L"HLAinteractionRoot.HLAmanager.HLAfederate.HLAservice.HLAunsubscribeObjectClassAttributes";
inline constexpr wchar_t service_group[] = L"HLAserviceGroup";
inline constexpr wchar_t service_invocation[] =
    L"HLAinteractionRoot.HLAmanager.HLAfederate.HLAreport.HLAreportServiceInvocation";
inline constexpr wchar_t manager_federate_object[] =
    L"HLAobjectRoot.HLAmanager.HLAfederate";

}  // namespace standard

namespace fixture {

inline constexpr wchar_t added_after_registration[] = L"AddedAfterRegistration";
inline constexpr wchar_t first_value[] = L"FirstValue";
inline constexpr wchar_t bar_quantity[] = L"BarQuantity";
inline constexpr wchar_t base_parameter[] = L"BaseParameter";
inline constexpr wchar_t best_effort_base[] = L"BestEffortBase";
inline constexpr wchar_t best_effort_child[] = L"BestEffortChild";
inline constexpr wchar_t child_parameter[] = L"ChildParameter";
inline constexpr wchar_t directed_target_marker[] = L"DirectedTargetMarker";
inline constexpr wchar_t efficiency[] = L"Efficiency";
inline constexpr wchar_t flavor[] = L"Flavor";
inline constexpr wchar_t second_value[] = L"SecondValue";
inline constexpr wchar_t identifier[] = L"Identifier";
inline constexpr wchar_t missing[] = L"Missing";
inline constexpr wchar_t missing_dimension[] = L"MissingDimension";
inline constexpr wchar_t missing_parameter[] = L"MissingParameter";
inline constexpr wchar_t name[] = L"Name";
inline constexpr wchar_t organic[] = L"Organic";
inline constexpr wchar_t pay_rate[] = L"PayRate";
inline constexpr wchar_t payload[] = L"Payload";
inline constexpr wchar_t payload_lower_case[] = L"payload";
inline constexpr wchar_t provider_a_value[] = L"ProviderAValue";
inline constexpr wchar_t provider_b_value[] = L"ProviderBValue";
inline constexpr wchar_t regional_value[] = L"RegionalValue";
inline constexpr wchar_t reliable_base_a[] = L"ReliableBaseA";
inline constexpr wchar_t reliable_base_b[] = L"ReliableBaseB";
inline constexpr wchar_t reliable_child[] = L"ReliableChild";
inline constexpr wchar_t server_id[] = L"ServerId";
inline constexpr wchar_t soda_flavor[] = L"SodaFlavor";
inline constexpr wchar_t sweetener[] = L"Sweetener";
inline constexpr wchar_t target_marker[] = L"TargetMarker";
inline constexpr wchar_t temperature_ok[] = L"TemperatureOk";
inline constexpr wchar_t tck_best_effort[] = L"TckBestEffort";
inline constexpr wchar_t tck_dimension_x[] = L"TckDimensionX";
inline constexpr wchar_t tck_dimension_y[] = L"TckDimensionY";
inline constexpr wchar_t umbra_custom_transport[] = L"UmbraCustomTransport";
inline constexpr wchar_t umbra_dimension_fixture[] = L"UmbraDimensionFixture";
inline constexpr wchar_t umbra_extended_set_switches[] =
    L"UmbraExtendedSetSwitches";
inline constexpr wchar_t umbra_extended_switch_payload[] =
    L"UmbraExtendedSwitchPayload";
inline constexpr wchar_t umbra_extension_report_payload[] =
    L"UmbraExtensionReportPayload";
inline constexpr wchar_t umbra_extension_switch_payload[] =
    L"UmbraExtensionSwitchPayload";
inline constexpr wchar_t umbra_region_x[] = L"UmbraRegionX";
inline constexpr wchar_t umbra_region_y[] = L"UmbraRegionY";
inline constexpr wchar_t umbra_region_z[] = L"UmbraRegionZ";
inline constexpr wchar_t umbra_regional_unreserved[] =
    L"UmbraRegionalUnreserved";
inline constexpr wchar_t umbra_transportation_fixture[] =
    L"UmbraTransportationFixture";
inline constexpr wchar_t umbra_best_effort_transportation_fixture[] =
    L"UmbraBestEffortTransportationFixture";
inline constexpr wchar_t umbra_transportation_fixture_attribute[] =
    L"UmbraTransportationFixtureAttribute";
inline constexpr wchar_t unowned_child[] = L"UnownedChild";
inline constexpr wchar_t value[] = L"Value";
inline constexpr wchar_t value_lower_case[] = L"value";
inline constexpr wchar_t auxiliary_value[] = L"AuxiliaryValue";
inline constexpr wchar_t base_value[] = L"BaseValue";
inline constexpr wchar_t derived_only_value[] = L"DerivedOnlyValue";
inline constexpr wchar_t tck_object_unqualified[] = L"TckObject";
inline constexpr wchar_t tck_interaction_unqualified[] = L"TckInteraction";
inline constexpr wchar_t tck_handle_attribute[] = L"TckHandleAttribute";
inline constexpr wchar_t tck_handle_child_attribute[] = L"TckHandleChildAttribute";
inline constexpr wchar_t tck_handle_parameter[] = L"TckHandleParameter";
inline constexpr wchar_t tck_handle_child_parameter[] = L"TckHandleChildParameter";
inline constexpr wchar_t tck_handle_dimension[] = L"TckHandleDimension";
inline constexpr wchar_t tck_handle_dimension_second[] = L"TckHandleDimensionSecond";
inline constexpr wchar_t tck_handle_transportation[] = L"TckHandleTransportation";

}  // namespace fixture

}  // namespace umbra::test::hla::wide
