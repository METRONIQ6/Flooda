import 'package:shared_preferences/shared_preferences.dart';

import '../models/flooda_models.dart';

class StorageService {
  static const _checklistKey = 'flooda_checklist_done_ids';
  static const _quizLastKey = 'flooda_quiz_last';
  static const _quizBestKey = 'flooda_quiz_best';
  static const _planContactKey = 'flooda_plan_contact';
  static const _planMeetingKey = 'flooda_plan_meeting';
  static const _planDestKey = 'flooda_plan_dest';
  static const _planMedKey = 'flooda_plan_med';

  static Future<void> loadChecklist(List<ChecklistItem> items) async {
    final prefs = await SharedPreferences.getInstance();
    final doneIds = prefs.getStringList(_checklistKey) ?? [];
    final idSet = doneIds.toSet();
    for (final item in items) {
      item.completed = idSet.contains(item.id.toString());
    }
  }

  static Future<void> saveChecklist(List<ChecklistItem> items) async {
    final prefs = await SharedPreferences.getInstance();
    final doneIds = items
        .where((e) => e.completed)
        .map((e) => e.id.toString())
        .toList();
    await prefs.setStringList(_checklistKey, doneIds);
  }

  static Future<(int, int)> loadQuizScores() async {
    final prefs = await SharedPreferences.getInstance();
    final last = prefs.getInt(_quizLastKey) ?? -1;
    final best = prefs.getInt(_quizBestKey) ?? -1;
    return (last, best);
  }

  static Future<void> saveQuizScores(int last, int best) async {
    final prefs = await SharedPreferences.getInstance();
    await prefs.setInt(_quizLastKey, last);
    await prefs.setInt(_quizBestKey, best);
  }

  static Future<FamilyPlan> loadFamilyPlan() async {
    final prefs = await SharedPreferences.getInstance();
    return FamilyPlan(
      emergencyContact: prefs.getString(_planContactKey) ?? '',
      meetingPoint: prefs.getString(_planMeetingKey) ?? '',
      evacuationDest: prefs.getString(_planDestKey) ?? '',
      medicalNote: prefs.getString(_planMedKey) ?? '',
    );
  }

  static Future<void> saveFamilyPlan(FamilyPlan plan) async {
    final prefs = await SharedPreferences.getInstance();
    await prefs.setString(_planContactKey, plan.emergencyContact);
    await prefs.setString(_planMeetingKey, plan.meetingPoint);
    await prefs.setString(_planDestKey, plan.evacuationDest);
    await prefs.setString(_planMedKey, plan.medicalNote);
  }

  static Future<void> resetAllData() async {
    final prefs = await SharedPreferences.getInstance();
    await prefs.remove(_checklistKey);
    await prefs.remove(_quizLastKey);
    await prefs.remove(_quizBestKey);
    await prefs.remove(_planContactKey);
    await prefs.remove(_planMeetingKey);
    await prefs.remove(_planDestKey);
    await prefs.remove(_planMedKey);
  }
}
