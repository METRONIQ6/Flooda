enum FloodPhase { before, during, after }

class SafetyTip {
  final int id;
  final FloodPhase phase;
  final String category;
  final String title;
  final String guidance;
  final String practicalExample;

  const SafetyTip({
    required this.id,
    required this.phase,
    required this.category,
    required this.title,
    required this.guidance,
    required this.practicalExample,
  });
}

class ChecklistItem {
  final int id;
  final String category;
  final String task;
  final String priority; // 'HIGH' | 'MEDIUM'
  bool completed;

  ChecklistItem({
    required this.id,
    required this.category,
    required this.task,
    required this.priority,
    this.completed = false,
  });
}

class EmergencyContact {
  final String service;
  final String number;
  final String scope;
  final String whenToCall;

  const EmergencyContact({
    required this.service,
    required this.number,
    required this.scope,
    required this.whenToCall,
  });
}

class QuizQuestion {
  final int id;
  final String question;
  final List<String> options;
  final int correctIndex;
  final String explanation;

  const QuizQuestion({
    required this.id,
    required this.question,
    required this.options,
    required this.correctIndex,
    required this.explanation,
  });
}

class FamilyPlan {
  String emergencyContact;
  String meetingPoint;
  String evacuationDest;
  String medicalNote;

  FamilyPlan({
    this.emergencyContact = '',
    this.meetingPoint = '',
    this.evacuationDest = '',
    this.medicalNote = '',
  });
}
