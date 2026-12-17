import 'package:flutter/material.dart';
import 'package:flutter_test/flutter_test.dart';
import 'package:flooda/main.dart';
import 'package:flooda/services/native_bridge.dart';

void main() {
  testWidgets('Flooda welcome and dashboard navigation test', (
    WidgetTester tester,
  ) async {
    await tester.pumpWidget(const FloodaApp());

    expect(find.text('FLOODA'), findsOneWidget);
    expect(find.text('BALAGOWTHAM G'), findsOneWidget);

    await tester.tap(find.text('Open Flooda Dashboard'));
    await tester.pumpAndSettle();

    expect(find.text('Family Flood Readiness'), findsOneWidget);
    expect(find.text('Flood Risk Check'), findsOneWidget);
    expect(find.text('One-Touch SOS'), findsOneWidget);
    expect(find.byIcon(Icons.brightness_6_outlined), findsOneWidget);
  });

  test('NativeBridge risk, supply, and decision logic tests', () {
    expect(
      NativeBridge.assessFloodRisk([false, false, false, false, false]),
      0,
    );
    expect(NativeBridge.assessFloodRisk([true, true, false, false, false]), 1);
    expect(NativeBridge.assessFloodRisk([true, true, true, true, false]), 2);

    expect(NativeBridge.calcWaterLiters(4, 3), 36);
    expect(NativeBridge.calcFoodKg(4, 3), 7.2);
    expect(NativeBridge.calcReadinessPct(3, 15), 20.0);
    expect(NativeBridge.decisionGuidance(0), contains('MCB'));
  });
}
